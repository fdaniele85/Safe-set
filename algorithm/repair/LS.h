//
// Created by daniele on 09/05/23.
//

#pragma once

#include "../entities/Solution.h"
#include <random>

namespace dferone::safe_set {

    class LS {
    public:
        explicit LS(const Instance &instance) : instance_(instance) {}
        void repair_solution(Solution &sol, std::mt19937 &mt);

    private:
        const Instance &instance_;
    };

} // dferone::safe_set
