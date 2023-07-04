//
// Created by daniele on 13/06/23.
//

#include "GRASP.h"
#include "../../entities/Incumbent.h"
#include "../destroy/BestKRemoveFinder.h"
#include <random.h>
#include <easylogging++.h>
#include <ranges.h>

namespace dferone::safe_set::tocoho {
    GRASP::GRASP(const Instance &instance, const Parameters &parameters) : instance_(instance), parameters_(parameters), mt_(parameters.seed) {
    }

    Solution GRASP::grasp() {
        Solution best(instance_);

        auto getNode = [this](uint n) { return instance_.getNode(n); };

        BestKInsertionFinder insertionFinder(instance_.getNumberOfNodes(), GreedyCriterion::k_numberOfEdges);

        while (!best.isFeasible()) {
            auto v = extraction(best, best.getNodes().complement() | std::views::transform(getNode));
            best.swap(v);
        }

        return destructive(best);
    }

    Solution GRASP::destructive(const Solution &s) const {
        Solution out { s };
        BestKRemoveFinder removeFinder(instance_.getNumberOfNodes(), GreedyCriterion::k_cost);

        for (const auto &pair : removeFinder.find(out)) {
            auto node = pair->first;
            out.swap(node);
            if (!out.isFeasible()) {
                out.swap(node);
            }
        }

        return out;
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
            auto s_prime = destructive(s);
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
        } else if (parameters_.algorithm == "adt") {
            best = adt();
        } else if (parameters_.algorithm == "tadt") {
            best = tadt();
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

    Solution GRASP::adt() {
        // FIXME gamma deve diventare un parametro
        auto gamma = 0.25;

        Solution s(instance_);
        Solution s_star(instance_);
        for (const auto &node : dferone::ranges::nodes(instance_.getGraph())) {
            s_star.swap(node);
        }

        auto l = 0u;
        auto found = false;

        do {
            dferone::containers::FiniteSet<uint> C { instance_.getNumberOfNodes(), s.getNodes().complement() };

            for (auto c  : s.getNodes().complement()) {
                auto s_cup_c = s;
                s_cup_c.swap(c);
                if (s_cup_c.isFeasible()) {
                    found = true;
                    auto s_prime = destructive(s_cup_c);
                    if (s_prime.getCost() < s_star.getCost()) {
                        s_star = s_prime;
                    }
                    C.remove(c);
                }
            }

            if (C.empty()) {
                break;
            }

            auto getNode = [this](uint n) { return instance_.getNode(n); };
            auto v_new = extraction(s, C | std::views::transform(getNode));
            s.swap(v_new);
            if (found) {
                ++l;
            }
        } while (l <= gamma * instance_.getNumberOfNodes());
        return s_star;
    }

    Solution GRASP::tadt() {
        // FIXME gamma deve diventare un parametro
        auto gamma = 0.25;

        auto getNode = [this](uint n) { return instance_.getNode(n); };

        Solution s(instance_);
        Solution s_star(instance_);
        for (const auto &node : dferone::ranges::nodes(instance_.getGraph())) {
            s_star.swap(node);
        }

        auto l = 0u;
        auto found = false;

        while (true) {
            dferone::containers::FiniteSet<uint> C { instance_.getNumberOfNodes(), s.getNodes().complement() };
            auto stop = false;

            while (!stop && !C.empty()) {
                auto v_new = extraction(s, C | std::views::transform(getNode));
                C.remove(instance_.getGraph().id(v_new));

                auto s_cup_v = s;
                s_cup_v.swap(v_new);
                if (s_cup_v.isFeasible()) {
                    found = true;
                    auto s_prime = destructive(s_cup_v);
                    if (s_prime.getCost() < s_star.getCost()) {
                        s_star = s_prime;
                    }
                } else {
                    s.swap(v_new);
                    if (found) {
                        ++l;
                    }
                    stop = true;
                }
            }

            if (l > gamma * instance_.getNumberOfNodes() || C.empty()) {
                break;
            }
        }

        return s_star;
    }

} // dferone::safe_set::tocoho