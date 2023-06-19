//
// Created by daniele on 13/06/23.
//

#include "GRASP.h"
#include "../../entities/Incumbent.h"
#include "../destroy/BestKRemoveFinder.h"
#include <random.h>
#include <easylogging++.h>

namespace dferone::safe_set::tocoho {
    GRASP::GRASP(const Instance &instance, const Parameters &parameters) : instance_(instance), parameters_(parameters), mt_(parameters.seed) {
    }

    Solution GRASP::grasp() {
        Solution best(instance_);

        BestKInsertionFinder insertionFinder(instance_.getNumberOfNodes(), GreedyCriterion::k_numberOfEdges);

        while (!best.isFeasible()) {
            auto v = extract(insertionFinder.find(best));
            best.swap(v);
        }

        destructive(best);
        return best;
    }

    void GRASP::destructive(Solution &s) {
        BestKRemoveFinder removeFinder(instance_.getNumberOfNodes(), GreedyCriterion::k_cost);

        for (const auto &pair : removeFinder.find(s)) {
            auto node = pair->first;
            s.swap(node);
            if (!s.isFeasible()) {
                s.swap(node);
            }
        }
    }

    Solution GRASP::sdt() {
        auto best = grasp();
        auto s = best;

        // FIXME gamma deve diventare un parametro
        auto gamma = 0.25;

        for (uint i = 0; i < static_cast<uint>(gamma * instance_.getNumberOfNodes()); ++i) {
            auto C = s.getAdjacentNodes();
            Graph::Node best_node { lemon::INVALID };
            double min { std::numeric_limits<double>::max() };

            for (const auto &node : C) {
                if (instance_.getCost(node) < min) {
                    min = instance_.getCost(node);
                    best_node = node;
                }
            }

            s.swap(best_node);
            auto s_prime = s;
            destructive(s_prime);
            if (s_prime.getCost() < best.getCost()) {
                best = s_prime;
            }
        }

        return best;
    }

    nlohmann::json GRASP::solve() {
        lemon::Timer timer(true);
        Solution best(instance_);
        if (parameters_.algorithm == "grasp") {
            best = grasp();
        } else if (parameters_.algorithm == "sdt") {
            best = sdt();
        } else {
            LOG(FATAL) << "Algorithm parameters_.algorithm not recognized.";
        }
        timer.stop();

        auto js = nlohmann::json::object();
        js["solution"] = best;
        js["time"] = nlohmann::json::object();
        js["time"]["wall"] = timer.realTime();
        js["time"]["system"] = timer.systemTime();
        js["time"]["user"] = timer.userTime();
        return js;
    }

    Graph::Node GRASP::extract(const std::vector<std::unique_ptr<InsertionPair>> &pairs) {
        if (parameters_.extractType == "hbss") {
            std::vector<double> weigths;
            double sum = 0.0;
            for (const auto &p : pairs) {
                auto value = std::pow(-p->second, parameters_.grasp_construction) + 1;
                sum += value;
                weigths.push_back(value);
            }

            for (auto &value : weigths) {
                value /= sum;
            }

            return pairs[dferone::random::roulette_wheel(weigths, mt_)]->first;
        } else {
            auto best_t = pairs.front()->second;
            auto worst_t = pairs.back()->second;
            auto threshold = parameters_.grasp_construction * worst_t + (1 - parameters_.grasp_construction) * best_t;
            std::vector<Graph::Node> rcl;
            for (const auto &p : pairs) {
                if (p->second <= threshold) {
                    rcl.push_back(p->first);
                }
            }
            return *dferone::random::selectRandom(rcl, mt_);

        }
    }
} // dferone::safe_set::tocoho