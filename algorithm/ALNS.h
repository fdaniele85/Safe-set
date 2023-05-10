//
// Created by daniele on 27/04/23.
//

#pragma once
#include <json.hpp>
#include "Parameters.h"
#include "../entities/Instance.h"

namespace dferone::safe_set {

        class ALNS {
        public:
            ALNS(const Instance &instance, const Parameters &parameters) : instance_(instance), parameters_(parameters) {}
            nlohmann::json solve();
        private:
            const Instance &instance_;
            const Parameters &parameters_;

        };

    } // dferone::safe_set