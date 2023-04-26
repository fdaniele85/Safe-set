//
// Created by daniele on 04/04/23.
//

#pragma once

#include "../entities/Instance.h"
#include "../entities/Solution.h"
#include "brkga_mp_ipr/chromosome.hpp"
#include "brkga_mp_ipr/fitness_type.hpp"
#include "../entities/Solution.h"

namespace dferone::safe_set {

    class Decoder {
    public:
        explicit Decoder(const Instance &instance);

        BRKGA::fitness_t decode(BRKGA::Chromosome &chromosome, bool rewrite);

        uint ls_ {0};
        uint total_ {0};
        uint infinity_ {0};

    private:
        const Instance &instance_;

        BRKGA::fitness_t ls(BRKGA::Chromosome &chromosome, Solution &s);
        BRKGA::fitness_t repair(BRKGA::Chromosome &chromosome, Solution &s);

        BRKGA::fitness_t best_cost_ { std::numeric_limits<BRKGA::fitness_t>::infinity() };
    };

}