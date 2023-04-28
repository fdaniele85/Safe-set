/*
 * IncumbentUpdated.cpp
 *
 *  Created on: 20 nov 2021
 *      Author: daniele
 */

#include "IncumbentUpdater.h"
#include <easylogging++.h>

namespace dferone::safe_set {

IncumbentUpdater::IncumbentUpdater(std::vector<Incumbent> &incumbents, lemon::Timer &timer, std::unique_ptr<Solution> &best_solution) : incumbents_(incumbents), timer_(timer), best_solution_(best_solution) {
}

IncumbentUpdater::~IncumbentUpdater() {
}

void IncumbentUpdater::on_iteration_end(
		mlpalns::AlgorithmStatus<Solution>& alg_status) {

    if (alg_status.new_best) {
		if (alg_status.best_solution.isFeasible()) {
			std::lock_guard<std::mutex> lg(mutex_);
			incumbents_.emplace_back(alg_status.best_solution.getCost(), timer_.realTime());
			best_solution_ = std::make_unique<Solution>(alg_status.best_solution);
		}
	}
}

}
