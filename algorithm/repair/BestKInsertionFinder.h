/*
 * BestKInsertionFinder.h
 *
 *  Created on: 10 nov 2021
 *      Author: daniele
 */

#pragma once

#include "../entities/Solution.h"

namespace dferone::safe_set {

    using InsertionPair = std::pair<Graph::Node, double>;

    class BestKInsertionFinder {
    public:
        BestKInsertionFinder(uint k, GreedyCriterion criterion);

        virtual ~BestKInsertionFinder() = default;

        [[nodiscard]] std::vector<std::unique_ptr<InsertionPair>> find(const Solution &sol) const;

        template <std::ranges::range Iterator>
        [[nodiscard]] std::vector<std::unique_ptr<InsertionPair>> find(const Solution &sol, Iterator nodes_to_add) const {
            const auto &instance = sol.getInstance();
            std::vector<std::unique_ptr<InsertionPair>> ret;
            for (const auto &node: nodes_to_add) {
                auto score = getScore(sol, node);
                add(ret, node, score);
            }

            return ret;
        }

        //[[nodiscard]] double getRegret(const std::vector<std::unique_ptr<InsertionPair>> &vec) const;


    private:
        uint k_;
        GreedyCriterion criterion_;

        void add(std::vector<std::unique_ptr<InsertionPair>> &vec, Graph::Node node, double s) const;

        [[nodiscard]] double getScore(const Solution &sol, Graph::Node node) const;
        [[nodiscard]] double getScore(const Solution &sol, uint node) const;
    };

} /* namespace dferone */
