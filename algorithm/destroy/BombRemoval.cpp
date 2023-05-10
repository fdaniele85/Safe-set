/*
 * BombRemoval.cpp
 *
 *  Created on: 10 nov 2021
 *      Author: daniele
 */

#include "BombRemoval.h"

#include <easylogging++.h>
#include <ranges.h>
#include <random.h>

namespace dferone::safe_set {

    BombRemoval::BombRemoval(const Instance &instance, int distance) :
            instance_(instance), distance_(distance) {
    }

    void BombRemoval::destroy_solution(Solution &sol, std::mt19937 &mt) {
        //LOG(DEBUG) << "Entro in Bomb Removal";

        // Randomly select the center among the nodes in the solution with uniform distribution
        auto center_index = *dferone::random::selectRandom(sol.getNodes(), mt);

        remove(sol, instance_.getGraph().nodeFromId(center_index), distance_);
    }

    void BombRemoval::remove(Solution &sol, Graph::Node node, int distance) {
        const auto &graph = instance_.getGraph();
        if (distance >= 0 && sol.isSelected(node)) {
            sol.swap(node);
            for (Graph::IncEdgeIt e(graph, node); e != lemon::INVALID; ++e) {
                if (graph.u(e) == node) {
                    remove(sol, graph.v(e), distance - 1);
                } else {
                    remove(sol, graph.u(e), distance - 1);
                }
            }
        }
    }

    std::unique_ptr<mlpalns::DestroyMethod<Solution>> BombRemoval::clone() const {
        return std::make_unique<BombRemoval>(instance_, distance_);
    }

} /* namespace dferone::safe_set */
