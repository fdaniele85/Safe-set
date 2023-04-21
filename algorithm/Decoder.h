//
// Created by daniele on 04/04/23.
//

#pragma once

#include "../entities/Instance.h"
#include "brkga_mp_ipr/chromosome.hpp"
#include "brkga_mp_ipr/fitness_type.hpp"

namespace dferone::safe_set {

    class Decoder {
    public:
        explicit Decoder(const Instance &instance);

        BRKGA::fitness_t decode(BRKGA::Chromosome &chromosome, bool rewrite);

        std::vector<uint> getSolution(const BRKGA::Chromosome &chromosome) const;

    private:
        const Instance &instance_;

        BRKGA::fitness_t ls(BRKGA::Chromosome &vector);
        BRKGA::fitness_t internal_decode(BRKGA::Chromosome &vector, bool rewrite);

        BRKGA::fitness_t best_cost_ { std::numeric_limits<BRKGA::fitness_t>::infinity() };
        uint ls_ {0};
        uint total_ {0};
        uint infinity_ {0};
    };

}