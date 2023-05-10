//
// Created by daniele on 10/05/23.
//

#include "GreedyRemoval.h"
#include "BestKRemoveFinder.h"
#include <random.h>

namespace dferone::safe_set {
    GreedyRemoval::GreedyRemoval(const Instance &instance, double percentage, GreedyCriterion criterion, double distribution_parameter) : instance_(instance), percentage_(percentage), criterion_(criterion), distribution_parameter_(distribution_parameter) {

    }

    void GreedyRemoval::destroy_solution(Solution &sol, std::mt19937 &mt) {
        auto to_remove = static_cast<uint>(std::ceil(percentage_ * sol.getNodes().size()));
        BestKRemoveFinder finder(sol.getNodes().size(), criterion_);

        while (to_remove > 0) {
            auto nodes = finder.find(sol);
            auto iterator = nodes.cbegin();
            if (distribution_parameter_ > 0) {
                iterator = dferone::random::selectRandom(nodes, mt, distribution_parameter_);
            }

            sol.swap((*iterator)->first);
            --to_remove;
        }
    }

    std::unique_ptr<mlpalns::DestroyMethod<Solution>> GreedyRemoval::clone() const {
        return std::make_unique<GreedyRemoval>(instance_, percentage_, criterion_, distribution_parameter_);
    }
} // dferone::safe_set