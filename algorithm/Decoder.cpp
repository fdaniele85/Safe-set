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
        Solution s(instance_, chromosome);
        auto cost = s.getCost();
#pragma omp critical
        {
            ++total_;
        };
        if (!s.isFeasible()) {
            return std::numeric_limits<double>::infinity();
            repair(chromosome, s);
        }

        assert(s.isFeasible());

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
            cost = ls(chromosome, s);
        }

        return cost;
    }

    BRKGA::fitness_t Decoder::ls(BRKGA::Chromosome &chromosome, Solution &s) {
        dferone::containers::FiniteSet<uint> selected(chromosome.size());
        for (uint i = 0; i < chromosome.size(); ++i) {
            if (chromosome[i] <= 0.5) {
                selected.add(i);
            }
        }

        auto best_cost = s.getCost();
        const auto &graph = instance_.getGraph();

        while (!selected.empty()) {
            auto max_node_id = selected[0];
            for (uint i = 1; i < selected.size(); ++i) {
                if (instance_.getCost(graph.nodeFromId(selected[i])) >
                    instance_.getCost(graph.nodeFromId(max_node_id))) {
                    max_node_id = selected[i];
                }
            }

            auto max_node = graph.nodeFromId(max_node_id);
            s.swap(max_node);
            auto c = s.getCost();
            if (c < best_cost) {
                best_cost = c;
                chromosome[max_node_id] = 0.9;
            } else {
                s.swap(max_node);
            }
            selected.remove(max_node_id);
        }

        return best_cost;
    }

    BRKGA::fitness_t Decoder::repair(BRKGA::Chromosome &chromosome, Solution &s) {
#pragma omp critical
        {
            ++infinity_;
        }
        while (!s.isFeasible()) {
            auto node = s.getAdjacentNode();
            s.swap(node);
            chromosome[instance_.getGraph().id(node)] = 0.1;
        }

        //LOG(INFO) << "Repair: " << s.getCost();
        return s.getCost();

    }
}