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
        const auto &graph = sol.getInstance().getGraph();
        auto transformer = [&graph](uint node){ return graph.nodeFromId(node);};
        auto ran = sol.getNodes().complement() | std::ranges::views::transform(transformer);
        return find(sol,ran);
    }

    double BestKInsertionFinder::getScore(const Solution &sol, Graph::Node node) const {
        if (criterion_ == GreedyCriterion::k_cost) {
            return sol.getInstance().getCost(node);
        }

        int count = static_cast<int>(sol.countSelectedInEdges(node));
        return -count;
    }

//    double BestKInsertionFinder::getRegret(
//            const std::vector<std::unique_ptr<InsertionPair>> &vec) const {
//        double s = 0.0;
//        for (const auto &v: vec) {
//            s += (v->second - vec[0]->second);
//        }
//        return s;
//    }

    void BestKInsertionFinder::add(
            std::vector<std::unique_ptr<InsertionPair>> &vec, Graph::Node node, double s) const {
        uint j = 0;
        while (j < vec.size()) {
            if (s < vec[j]->second) {
                break;
            }
            ++j;
        }

        if (j < k_) {
            vec.insert(vec.begin() + j,
                       std::make_unique<InsertionPair>(node, s));
        }
    }

    [[nodiscard]] double BestKInsertionFinder::getScore(const Solution &sol, uint node) const {
        return getScore(sol, sol.getInstance().getGraph().nodeFromId(node));
    }

} /* namespace dferone::medical_specimens */
