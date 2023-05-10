//
// Created by daniele on 27/04/23.
//

#include "RandomRemove.h"

#include <random.h>

namespace dferone::safe_set {
    RandomRemove::RandomRemove(const Instance &instance, double percentage) : instance_(instance), percentage_(percentage) {
    }

    void RandomRemove::destroy_solution(Solution &sol, std::mt19937 &mt) {
        auto nodes = sol.getNodes();
        int to_remove = percentage_ * nodes.size();
        while (to_remove > 0) {
            auto node_id = *dferone::random::selectRandom(nodes, mt);
            auto node = instance_.getGraph().nodeFromId(node_id);
            sol.swap(node);
            nodes.remove(node_id);
            --to_remove;
        }
    }

    std::unique_ptr<mlpalns::DestroyMethod<Solution>> RandomRemove::clone() const {
        return std::make_unique<RandomRemove>(instance_, percentage_);
    }
} // dferone::safe_set