//
// Created by daniele on 27/04/23.
//

#include "GreedyOnWeight.h"
#include <containers/FiniteSet.h>
#include <easylogging++.h>

namespace dferone::safe_set {
    std::unique_ptr<mlpalns::RepairMethod<Solution>> GreedyOnWeight::clone() const {
        return std::make_unique<GreedyOnWeight>(instance_);
    }

    void GreedyOnWeight::repair_solution(Solution &sol, std::mt19937 &mt) {
        auto used = sol.getNodes();
        std::vector<uint> nodes;
        for (uint i = 0; i < instance_.getNumberOfNodes(); ++i) {
            if (!used.contains(i)) {
                nodes.push_back(i);
            }
        }

        auto comparator = [this](uint n1, uint n2) {
            return instance_.getCost(n1) < instance_.getCost(n2);
        };

        std::ranges::sort(nodes, comparator);

        for (auto node_id: nodes) {
            sol.swap(node_id);
            if (sol.isFeasible()) {
                break;
            }
        }
    }
} // dferone::safe_set