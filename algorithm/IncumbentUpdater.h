#pragma once

#include "mlpalns/AlgorithmVisitor.h"

#include "../entities/Incumbent.h"
#include <lemon/time_measure.h>
#include "../entities/Solution.h"
#include <mutex>

namespace dferone::safe_set {

class IncumbentUpdater: public mlpalns::AlgorithmVisitor<Solution> {
public:
	IncumbentUpdater(const Instance &instance, std::vector<Incumbent> &incumbents, lemon::Timer &timer, std::unique_ptr<Solution> &best_solution);
	virtual ~IncumbentUpdater();

    virtual void on_algorithm_start(std::vector<mlpalns::DestroyMethod<Solution>*>& destroy, std::vector<mlpalns::RepairMethod<Solution>*>& repair,
                                    const std::vector<std::string>& destroy_methods_desc, const std::vector<std::string>& repair_methods_desc) override {};

    virtual void on_prerun_end(std::vector<mlpalns::DestroyMethod<Solution>*>& destroy, std::vector<mlpalns::RepairMethod<Solution>*>& repair) override {};

    virtual void on_iteration_end(mlpalns::AlgorithmStatus<Solution>& alg_status) override;

    virtual void on_many_iters_without_improvement(std::vector<mlpalns::DestroyMethod<Solution>*>& destroy, std::vector<mlpalns::RepairMethod<Solution>*>& repair) override {};


private:
    const Instance &instance_;
    std::vector<Incumbent> &incumbents_;
	lemon::Timer &timer_;
	std::mutex mutex_;
	std::unique_ptr<Solution> &best_solution_;
};

}