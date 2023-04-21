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
#include <containers/FiniteSet.h>

namespace dferone::safe_set {
    Decoder::Decoder(const Instance &instance) : instance_(instance) {
    }

    BRKGA::fitness_t Decoder::decode(BRKGA::Chromosome &chromosome, bool rewrite) {
        auto cost = internal_decode(chromosome, rewrite);
#pragma omp critical
        {
            ++total_;
        };
        if (cost < std::numeric_limits<BRKGA::fitness_t>::infinity()) {
            bool perform_ls = false;
#pragma omp critical
            {
                if (cost < best_cost_) {
                    best_cost_ = cost;
                }

                //LOG(INFO) << cost << " <= " << ( best_cost_ + 0.10 * best_cost_);
                if (cost <= best_cost_ + 0.01 * best_cost_) {
                    ++ls_;
                    perform_ls = true;
                }
            }
            if (perform_ls) {
                //LOG(INFO) << ls_ << "/" << total_;
                cost = ls(chromosome);
            }
        } else {
            ++infinity_;
            LOG(INFO) << "Inf: " << infinity_ << "/" << total_;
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

    BRKGA::fitness_t Decoder::ls(BRKGA::Chromosome &chromosome) {
        dferone::containers::FiniteSet<uint> selected(chromosome.size());
        for (uint i = 0; i < chromosome.size(); ++i) {
            if (chromosome[i] <= 0.5) {
                selected.add(i);
            }
        }

        auto best_cost = internal_decode(chromosome, false);
        const auto &graph = instance_.getGraph();

        while (!selected.empty()) {
            auto max_node = selected[0];
            for (uint i = 1; i < selected.size(); ++i) {
                if (instance_.getCost(graph.nodeFromId(selected[i])) >
                    instance_.getCost(graph.nodeFromId(max_node))) {
                    max_node = selected[i];
                }
            }

            auto temp = chromosome[max_node];
            chromosome[max_node] = 0.9;
            auto c = internal_decode(chromosome, false);
            if (c < best_cost) {
                best_cost = c;
            } else {
                chromosome[max_node] = temp;
            }
            selected.remove(max_node);
        }

        return best_cost;
    }

    BRKGA::fitness_t Decoder::internal_decode(BRKGA::Chromosome &chromosome, bool rewrite) {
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
}