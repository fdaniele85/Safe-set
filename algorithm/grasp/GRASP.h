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
#include <lemon/time_measure.h>

namespace dferone::safe_set::tocoho {

    class GRASP {
    public:
        GRASP(const Instance &instance, const Parameters &parameters);
        nlohmann::json solve();

    private:
        const Instance &instance_;
        const Parameters &parameters_;
        mutable std::mt19937 mt_;

        Graph::Node extract(const std::vector<std::unique_ptr<InsertionPair>> &pairs);
        template <std::ranges::range Range>
        Graph::Node extraction(const Solution &s, Range C) {
            BestKInsertionFinder insertionFinder(instance_.getNumberOfNodes(), GreedyCriterion::k_numberOfEdges);

            auto pairs = insertionFinder.find(s, C);
            return extract(pairs);
        }

        [[nodiscard]] Solution grasp();
        [[nodiscard]] Solution sdt();
        [[nodiscard]] Solution adt();
        [[nodiscard]] Solution tadt();
        [[nodiscard]] Solution destructive(const Solution &s) const;
    };

} // dferone::safe_set::tocoho
