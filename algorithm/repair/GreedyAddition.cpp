//
// Created by daniele on 27/04/23.
//

#include "GreedyAddition.h"

namespace dferone::safe_set {
        std::unique_ptr<mlpalns::RepairMethod<Solution>> GreedyAddition::clone() const {
            return std::make_unique<GreedyAddition>(instance_);
        }

    void GreedyAddition::repair_solution(Solution &sol, std::mt19937 &mt) {
        while (!sol.isFeasible()) {
            auto node = sol.getAdjacentNode();
            sol.swap(node);
        }
    }
} // dferone::safe_set