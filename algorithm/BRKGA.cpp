//
// Created by daniele on 14/04/23.
//

#include "BRKGA.h"

#include <brkga_mp_ipr/brkga_mp_ipr.hpp>
#include <lemon/time_measure.h>
#include "Distance.h"
#include "../entities/Incumbent.h"
#include <easylogging++.h>

namespace dferone::safe_set {
    BRKGA::BRKGA(const Instance &instance, const Parameters &parameters) : instance_(instance), parameters_(parameters),
                                                                           decoder_(instance_) {
    }

    nlohmann::json BRKGA::solve() {
        auto js = nlohmann::json::object();

        //auto [brkga_params, control_params] = ::BRKGA::readConfiguration("../pars.txt");
        ::BRKGA::BrkgaParams brkga_params;
        brkga_params.bias_type = ::BRKGA::BiasFunctionType::LOGINVERSE;
        brkga_params.pr_number_pairs = 1;
        brkga_params.pr_minimum_distance = 0.25;
        brkga_params.pr_type = ::BRKGA::PathRelinking::Type::DIRECT;
        brkga_params.pr_selection = ::BRKGA::PathRelinking::Selection::BESTSOLUTION;
        brkga_params.elite_percentage = parameters_.elite_percentage;
        brkga_params.mutants_percentage = parameters_.mutant_percentage;
        brkga_params.num_elite_parents = parameters_.elite_parents;
        brkga_params.total_parents = parameters_.parents;
        brkga_params.num_independent_populations = parameters_.populations;
        brkga_params.population_size = parameters_.population_size;
        brkga_params.alpha_block_size = 1.0;
        brkga_params.pr_percentage = 1.0;

        ::BRKGA::BRKGA_MP_IPR<dferone::safe_set::Decoder> algorithm(
                decoder_, ::BRKGA::Sense::MINIMIZE, parameters_.seed,
                instance_.getNumberOfNodes(), brkga_params, parameters_.threads);

        std::vector<Incumbent> incumbents;
        auto best_cost = std::numeric_limits<double>::infinity();
        lemon::Timer t(true);
        algorithm.initialize();
        if (algorithm.getBestFitness() < best_cost) {
            best_cost = algorithm.getBestFitness();
            incumbents.emplace_back(best_cost, t.realTime());
        }
        LOG(INFO) << "Inizializzazione. " << t.realTime() << " s, cost: " << algorithm.getBestFitness();
        auto evolutions = 0;
        auto evolutions_wi = 0;
        std::shared_ptr<::BRKGA::DistanceFunctionBase> dist_func = std::make_shared<dferone::safe_set::Distance>();
        while (true) {
            if (parameters_.max_iterations > 0 && evolutions > parameters_.max_iterations) {
                break;
            }
            if (parameters_.max_iterations_wi > 0 && evolutions_wi > parameters_.max_iterations_wi) {
                break;
            }
            if (parameters_.max_time > 0 && t.realTime() > parameters_.max_time) {
                break;
            }

            ++evolutions;
            ++evolutions_wi;

            algorithm.evolve(1);
            if (algorithm.getBestFitness() < best_cost) {
                best_cost = algorithm.getBestFitness();
                incumbents.emplace_back(best_cost, t.realTime());
                evolutions_wi = 0;
            }
            LOG_EVERY_N(10, INFO) << evolutions << " Evoluzioni. " << t.realTime() << " s, cost: " << algorithm.getBestFitness();

            if (parameters_.pr_iterations > 0 && evolutions % parameters_.pr_iterations == 0) {
                long max_time = 0;
                if (parameters_.max_time > 0) {
                    max_time = parameters_.max_time - t.realTime();
                    if (max_time < 0) {
                        break;
                    }
                }

                LOG(INFO) << "Starting PR with max time: " << max_time;

                algorithm.pathRelink(
                        brkga_params.pr_type,
                        brkga_params.pr_selection,
                        dist_func,
                        brkga_params.pr_number_pairs,
                        brkga_params.pr_minimum_distance,
                        parameters_.block_size, // block_size doesn't not matter for permutation.
                        max_time,
                        brkga_params.pr_percentage);
                LOG(INFO) << "PR. " << t.realTime() << " s, cost: " << algorithm.getBestFitness();
            }


        }
        t.stop();


        js["time"] = nlohmann::json::object();
        js["time"]["wall"] = t.realTime();
        js["time"]["system"] = t.systemTime();
        js["time"]["user"] = t.userTime();
        js["solution"] = nlohmann::json::object();
        Solution s(instance_, algorithm.getBestChromosome());
        auto p = s.countComponents();
        LOG(INFO) << "<" << p.first << ", " << p.second << ">";
        js["solution"]["nodes"] = s.getNodes();
        js["solution"]["cost"] = algorithm.getBestFitness();
        js["incumbents"] = incumbents;

        LOG(INFO) << "Total: " << decoder_.total_ << ", ls: " << decoder_.ls_ << ", repair: " << decoder_.infinity_;

        return js;
    }
} // dferone::safe_set