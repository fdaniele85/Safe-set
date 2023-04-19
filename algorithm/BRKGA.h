//
// Created by daniele on 14/04/23.
//

#pragma once

#include "../entities/Instance.h"
#include "Parameters.h"
#include "Decoder.h"
#include <json.hpp>

namespace dferone::safe_set {

    class BRKGA {
    public:
        BRKGA(const Instance &instance, const Parameters &parameters);
        nlohmann::json solve();

    private:
        const Instance &instance_;
        const Parameters &parameters_;
        Decoder decoder_;
    };

} // dferone::safe_set
