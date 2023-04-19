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

    };

}