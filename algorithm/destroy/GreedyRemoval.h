//
// Created by daniele on 10/05/23.
//

#pragma once

#include <mlpalns/DestroyMethod.h>
#include "../entities/Solution.h"

namespace dferone::safe_set {

        class GreedyRemoval : public mlpalns::DestroyMethod<Solution> {
        public:
            GreedyRemoval(const Instance &instance, double percentage, GreedyCriterion criterion, double distribution_parameter = 0.0);

            void destroy_solution(Solution& sol, std::mt19937& mt) override;

            /// @return A cloned object pointer
            [[nodiscard]] std::unique_ptr<DestroyMethod<Solution>> clone() const override;

        private:
            const Instance &instance_;
            double percentage_;
            GreedyCriterion criterion_;
            double distribution_parameter_;
        };

    } // dferone::safe_set
