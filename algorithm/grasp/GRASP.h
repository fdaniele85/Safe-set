//
// Created by daniele on 13/06/23.
//

#pragma once

#include "../../entities/Instance.h"
#include "../../entities/Solution.h"
#include "../repair/BestKInsertionFinder.h"
#include "../Parameters.h"
#include <json.hpp>
#include <random>

namespace dferone::safe_set::tocoho {

    class GRASP {
    public:
        GRASP(const Instance &instance, const Parameters &parameters);
        nlohmann::json grasp();

    private:
        const Instance &instance_;
        const Parameters &parameters_;
        mutable std::mt19937 mt_;

        Graph::Node extract(const std::vector<std::unique_ptr<InsertionPair>> &pairs);
    };

} // dferone::safe_set::tocoho
