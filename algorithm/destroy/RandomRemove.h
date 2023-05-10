//
// Created by daniele on 27/04/23.
//

#pragma once

#include "../../entities/Solution.h"
#include <mlpalns/DestroyMethod.h>

namespace dferone::safe_set {

        class RandomRemove : public mlpalns::DestroyMethod<Solution> {
        public:
            RandomRemove(const Instance &instance, double percentage);

            void destroy_solution(Solution& sol, std::mt19937& mt) override;

            /// @return A cloned object pointer
            [[nodiscard]] std::unique_ptr<DestroyMethod<Solution>> clone() const override;

        private:
            const Instance &instance_;
            double percentage_;
        };

    } // dferone::safe_set