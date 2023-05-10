//
// Created by daniele on 27/04/23.
//

#pragma once

#include "../../entities/Solution.h"
#include <mlpalns/RepairMethod.h>
#include "BestKInsertionFinder.h"

namespace dferone::safe_set {

    /// Greedy addition operator:
    ///   if GreedyCriterion == k_numberOfEdges adds the node with the highest number of edges not in the cut
    ///   if GreedyCriterion == k_cost adds the node with the lowest cost
    class GreedyAddition : public mlpalns::RepairMethod<Solution> {
    public:
        GreedyAddition(const Instance &instance, GreedyCriterion criterion, double distribution_parameter = 0.0)
                : instance_(instance), criterion_(criterion), distribution_parameter_(distribution_parameter) {}

        void repair_solution(Solution &sol, std::mt19937 &mt) override;

        [[nodiscard]] std::unique_ptr<mlpalns::RepairMethod<Solution>> clone() const override;

    private:
        const Instance &instance_;
        GreedyCriterion criterion_;
        double distribution_parameter_;
    };

} // dferone::safe_set