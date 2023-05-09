//
// Created by daniele on 27/04/23.
//

#include "GreedyAddition.h"
#include "BestKInsertionFinder.h"
#include <random.h>
#include <easylogging++.h>

namespace dferone::safe_set {
    std::unique_ptr<mlpalns::RepairMethod<Solution>> GreedyAddition::clone() const {
        return std::make_unique<GreedyAddition>(instance_, criterion_, distribution_parameter_);
    }

    void GreedyAddition::repair_solution(Solution &sol, std::mt19937 &mt) {
        BestKInsertionFinder finder(instance_.getNumberOfNodes(), criterion_);

        while (!sol.isFeasible()) {
            auto nodes = finder.find(sol);
            auto iterator = nodes.cbegin();
            if (distribution_parameter_ > 0) {
                iterator = dferone::random::selectRandom(nodes, mt, distribution_parameter_);
            }

            sol.swap((*iterator)->first);
            nodes.erase(iterator);
        }
    }
} // dferone::safe_set