//
// Created by daniele on 13/06/23.
//

#include "GRASP.h"
#include <lemon/time_measure.h>
#include "../../entities/Incumbent.h"
#include "../destroy/BestKRemoveFinder.h"
#include <random.h>

namespace dferone::safe_set::tocoho {
    GRASP::GRASP(const Instance &instance, const Parameters &parameters) : instance_(instance), parameters_(parameters), mt_(parameters.seed) {
    }

    nlohmann::json GRASP::grasp() {
        lemon::Timer timer(true);
        timer.stop();
        Solution best(instance_);

        BestKInsertionFinder insertionFinder(instance_.getNumberOfNodes(), GreedyCriterion::k_numberOfEdges);
        BestKRemoveFinder removeFinder(instance_.getNumberOfNodes(), GreedyCriterion::k_cost);

        while (!best.isFeasible()) {
            auto v = extract(insertionFinder.find(best));
            best.swap(v);
        }

        for (const auto &pair : removeFinder.find(best)) {
            auto node = pair->first;
            best.swap(node);
            if (!best.isFeasible()) {
                best.swap(node);
            }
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