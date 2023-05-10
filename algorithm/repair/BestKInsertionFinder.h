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

        [[nodiscard]] std::vector<std::unique_ptr<InsertionPair>>
        find(const Solution &sol) const;

        //[[nodiscard]] double getRegret(const std::vector<std::unique_ptr<InsertionPair>> &vec) const;


    private:
        uint k_;
        GreedyCriterion criterion_;

        void add(std::vector<std::unique_ptr<InsertionPair>> &vec, Graph::Node node, double s) const;

        double getScore(const Solution &sol, Graph::Node node) const;
    };

} /* namespace dferone */
