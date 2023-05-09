/*
 * BestKInsertionFinder.cpp
 *
 *  Created on: 10 nov 2021
 *      Author: daniele
 */

#include "BestKInsertionFinder.h"

#include <easylogging++.h>
#include <ranges.h>

namespace dferone::safe_set {

    BestKInsertionFinder::BestKInsertionFinder(uint k, GreedyCriterion criterion) :
            k_(k), criterion_(criterion) {
    }

    std::vector<std::unique_ptr<InsertionPair>> BestKInsertionFinder::find(const Solution &sol) const {
        const auto &instance = sol.getInstance();
        std::vector<std::unique_ptr<InsertionPair>> ret;
        for (auto node : dferone::ranges::nodes(instance.getGraph())) {
            if (sol.isSelected(node)) {
                continue;
            }

            if (criterion_ == GreedyCriterion::k_numberOfEdges) {
                uint count = 0;
                for (Graph::IncEdgeIt e(instance.getGraph(), node); e != lemon::INVALID; ++e) {
                    if (sol.isSelected(e)) {
                        ++count;
                    }
                }
                add(ret, node, count);
            } else {
                add(ret, node, instance.getCost(node));
            }
        }

        return ret;
    }

    double BestKInsertionFinder::getRegret(
            const std::vector<std::unique_ptr<InsertionPair>> &vec) const {
        double s = 0.0;
        for (const auto &v: vec) {
            s += (v->second - vec[0]->second);
        }
        return s;
    }

    void BestKInsertionFinder::add(
            std::vector<std::unique_ptr<InsertionPair>> &vec, Graph::Node node, double s) const {
        uint j = 0;
        while (j < vec.size()) {
            if (criterion_ == GreedyCriterion::k_numberOfEdges) {
                if (s > vec[j]->second) {
                    break;
                }
            } else if (s < vec[j]->second) {
                break;
            }
            ++j;
        }

        if (j < k_) {
            vec.insert(vec.begin() + j,
                       std::make_unique<InsertionPair>(node, s));
        }
    }

} /* namespace dferone::medical_specimens */
