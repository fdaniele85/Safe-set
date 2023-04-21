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
#include "../entities/Solution.h"

namespace dferone::safe_set {
    Decoder::Decoder(const Instance &instance) : instance_(instance) {
    }

    BRKGA::fitness_t Decoder::decode(BRKGA::Chromosome &chromosome, bool rewrite) {
        auto cost = make_solution(chromosome, rewrite);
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
            //LOG(INFO) << "Inf: " << infinity_ << "/" << total_;
        }
        return cost;
    }

    BRKGA::fitness_t Decoder::ls(BRKGA::Chromosome &chromosome) {
        dferone::containers::FiniteSet<uint> selected(chromosome.size());
        for (uint i = 0; i < chromosome.size(); ++i) {
            if (chromosome[i] <= 0.5) {
                selected.add(i);
            }
        }

        Solution s(instance_, chromosome);

        auto best_cost = s.getCost();
        const auto &graph = instance_.getGraph();

        while (!selected.empty()) {
            auto max_node = selected[0];
            for (uint i = 1; i < selected.size(); ++i) {
                if (instance_.getCost(graph.nodeFromId(selected[i])) >
                    instance_.getCost(graph.nodeFromId(max_node))) {
                    max_node = selected[i];
                }
            }

            s.swap(graph.nodeFromId(max_node));
            auto c = s.getCost();
            if (c < best_cost) {
                best_cost = c;
                chromosome[max_node] = 0.9;
            } else {
                s.swap(graph.nodeFromId(max_node));
            }
            selected.remove(max_node);
        }

        return best_cost;
    }

    BRKGA::fitness_t Decoder::make_solution(BRKGA::Chromosome &vector, bool rewrite) {
#ifdef _OPENMP
        LOG(DEBUG) << "Thread: " << omp_get_thread_num();
#endif
        Solution s(instance_, vector);

        if (!s.isFeasible()) {
            return std::numeric_limits<BRKGA::fitness_t>::infinity();
        }

        return s.getCost();
    }
}