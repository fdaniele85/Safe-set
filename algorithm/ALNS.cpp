//
// Created by daniele on 27/04/23.
//

#include "ALNS.h"

#include <random>
#include <mlpalns/PALNS.h>
#include "repair/GreedyAddition.h"
#include "destroy/RandomRemove.h"
#include "destroy/BombRemoval.h"
#include "destroy/GreedyRemoval.h"
#include <lemon/time_measure.h>
#include "../entities/Incumbent.h"
#include "IncumbentUpdater.h"

namespace dferone::safe_set {

    nlohmann::json ALNS::solve() {
        std::mt19937 mt(parameters_.seed);

        mlpalns::PALNS<Instance, Solution> alns(instance_, parameters_.seed);

        GreedyAddition gi(instance_, GreedyCriterion::k_numberOfEdges, 0.1);
        GreedyAddition gow(instance_, GreedyCriterion::k_cost, 0.1);
        GreedyRemoval gr(instance_, 0.25, GreedyCriterion::k_numberOfEdges, 0.1);
        GreedyRemoval grow(instance_, 0.25, GreedyCriterion::k_cost, 0.1);
        RandomRemove rr1(instance_, 0.25);
        RandomRemove rr2(instance_, 0.5);
        RandomRemove rr3(instance_, 0.1);
        BombRemoval br(instance_, 2);

        alns.add_repair_method(gi, "Greedy Insertion");
        alns.add_repair_method(gow, "GreedyOnWeight");

        alns.add_destroy_method(rr1, "rr1");
        alns.add_destroy_method(rr2, "rr2");
        alns.add_destroy_method(rr3, "rr3");
        alns.add_destroy_method(br, "Bomb Removal");
        alns.add_destroy_method(gr, "Greedy Removal");
        alns.add_destroy_method(grow, "Greedy Removal On Weight");


        mlpalns::Parameters internal_parameters;
//        internal_parameters.sa_params.init_accept_ratio_50p = parameters_.init_ratio_50p;
//        internal_parameters.sa_params.end_accept_ratio_50p = parameters_.end_ratio_50p;
//        internal_parameters.score_decay = parameters_.decay_factor;

        lemon::Timer timer(true);


        std::unique_ptr<Solution> internal_best { nullptr };
        std::vector<Incumbent> incumbents;
        std::unique_ptr<mlpalns::AlgorithmVisitor<Solution>> visitor = std::make_unique<IncumbentUpdater>(instance_, incumbents, timer, internal_best);
        alns.set_algorithm_visitor(visitor);

        LOG(INFO) << "PRima della costruzione";
        std::vector<double> ch(instance_.getNumberOfNodes());
        std::uniform_real_distribution<double> dis(0, 1);
        for (uint i = 0; i < ch.size(); ++i) {
            ch[i] = dis(mt);
        }
        Solution first(instance_, ch);

        gi.repair_solution(first, mt);
//    first.debugServiceStations();
        LOG(INFO) << "Dopo costruzione: " << first.getCost() << "(" << first.isFeasible() << ")";
//    LOG(DEBUG) << instance_->getMaximumDistance();
//    exit(1);

        if (first.isFeasible()) {
            incumbents.emplace_back(first.getCost(), timer.realTime());
            internal_best = std::make_unique<Solution>(first);
        }

        if (parameters_.max_iterations > 0) {
            internal_parameters.max_iters = parameters_.max_iterations;
        }
        else {
            internal_parameters.max_iters = 0;
        }

        if (parameters_.max_iterations_wi > 0) {
            internal_parameters.iters_without_improvement_max = parameters_.max_iterations_wi;
        }
        else {
            internal_parameters.iters_without_improvement_max = std::numeric_limits<std::uint32_t>::max();
        }

        if (parameters_.max_time > 0) {
            double time = static_cast<double>(parameters_.max_time);
            internal_parameters.max_seconds = (time * 3) / 4;
            internal_parameters.preliminary_run_max_seconds = time / 4;
            internal_parameters.prerun_iters = std::numeric_limits<std::uint32_t>::max();
            LOG(INFO) << "Tempo residuo: " << time << ". Assegnato " << internal_parameters.preliminary_run_max_seconds << " per prerun e " << internal_parameters.max_seconds << " per il restante.";
        }
        else {
            internal_parameters.max_seconds = std::numeric_limits<double>::max();
        }

        auto final = alns.go(first, parameters_.threads, internal_parameters);
#ifndef NDEBUG
//    final.debugServiceStations();
        //LOG(DEBUG) << final.getNodes();
#endif

        timer.stop();

        if (!final.isFeasible()) {
            if (internal_best) {
                final = *internal_best;
            }
        }

//#ifndef NDEBUG
//	final.inspect();
//#endif

        auto js = nlohmann::json::object();
        js["incumbents"] = incumbents;
        js["construction_solution"] = first;
        js["solution"] = final;
        js["time"] = nlohmann::json::object();
        js["time"]["wall"] = timer.realTime();
        js["time"]["system"] = timer.systemTime();
        js["time"]["user"] = timer.userTime();

        return js;
    }
} // dferone::safe_set