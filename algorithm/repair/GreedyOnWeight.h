//
// Created by daniele on 27/04/23.
//

#pragma once

#include "../../entities/Solution.h"
#include <mlpalns/RepairMethod.h>

namespace dferone::safe_set {

        class GreedyOnWeight: public mlpalns::RepairMethod<Solution> {
        public:
            explicit GreedyOnWeight(const Instance &instance) : instance_(instance) {}
            void repair_solution(Solution& sol, std::mt19937& mt) override;
            [[nodiscard]] std::unique_ptr<mlpalns::RepairMethod<Solution>> clone() const override;

        private:
            const Instance &instance_;
        };

    } // dferone::safe_set