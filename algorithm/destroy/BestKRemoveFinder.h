#pragma once

#include "../entities/Solution.h"

namespace dferone::safe_set {

    using RemovePair = std::pair<Graph::Node, double>;

    // TODO si potrebbe fare un po' di refactoring e mettere insieme BestKRemove e BestKInsert
    class BestKRemoveFinder {
    public:
        BestKRemoveFinder(uint k, GreedyCriterion criterion);

        virtual ~BestKRemoveFinder() = default;

        [[nodiscard]] std::vector<std::unique_ptr<RemovePair>> find(const Solution &sol) const;

    private:
        uint k_;
        GreedyCriterion criterion_;

        void add(std::vector<std::unique_ptr<RemovePair>> &vec, Graph::Node node, double s) const;

        double getScore(const Solution &sol, Graph::Node node) const;
    };

} /* namespace dferone */
