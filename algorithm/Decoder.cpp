//
// Created by daniele on 04/04/23.
//

#include "Decoder.h"
#include <algorithm>
#ifdef _OPENMP
#include <omp.h>
#endif
#include "easylogging++.h"
#include <lemon/adaptors.h>
#include <lemon/connectivity.h>
#include "ranges.h"

namespace dferone::safe_set {
    Decoder::Decoder(const Instance &instance) : instance_(instance) {
    }

    BRKGA::fitness_t Decoder::decode(BRKGA::Chromosome &chromosome, bool rewrite) {
#ifdef _OPENMP
        LOG(DEBUG) << "Thread: " << omp_get_thread_num();
#endif
        const auto &g = instance_.getGraph();
        BRKGA::fitness_t cost = 0.0;
        Graph::EdgeMap<bool> selected_edges(g, true);
        Graph::NodeMap<int> components(g);
        Graph::NodeMap<bool> selected_nodes(g, false);
        std::vector<Graph::Edge> cut;

        bool at_least_one_selected = false;

        for (auto node : dferone::ranges::nodes(g)) {
            if (chromosome[g.id(node)] <= 0.5) {
                cost += instance_.getCost(node);
                selected_nodes[node] = true;
                at_least_one_selected = true;
            }
        }

        if (!at_least_one_selected) {
            return std::numeric_limits<BRKGA::fitness_t>::infinity();
        }

        for (auto edge : dferone::ranges::edges(g)) {
            if (selected_nodes[g.u(edge)] != selected_nodes[g.v(edge)]) {
                selected_edges[edge] = false;
                cut.push_back(edge);
            }
        }

        auto filtered = lemon::filterEdges(g, selected_edges);
        auto n_of_comp = lemon::connectedComponents(filtered, components);


        std::vector<double> components_weight(n_of_comp, 0.0);

        for (auto node : dferone::ranges::nodes(g)) {
            components_weight[components[node]] += instance_.getCost(node);
        }

        for (auto edge : cut) {
            auto u = g.u(edge);
            auto v = g.v(edge);
            if (selected_nodes[u]) {
                if (components_weight[components[u]]  < components_weight[components[v]]) {
                     return std::numeric_limits<BRKGA::fitness_t>::infinity();
                }
            } else if (components_weight[components[v]]  < components_weight[components[u]]) {
                return std::numeric_limits<BRKGA::fitness_t>::infinity();
            }
        }

        return cost;
    }

    std::vector<uint> Decoder::getSolution(const BRKGA::Chromosome &chromosome) const {
        const auto &g = instance_.getGraph();
        std::vector<uint> ret;
        for (auto node : dferone::ranges::nodes(g)) {
            if (chromosome[g.id(node)] <= 0.5) {
                ret.push_back(g.id(node));
            }
        }

        return ret;
   }
}