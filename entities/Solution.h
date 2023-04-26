//
// Created by daniele on 21/04/23.
//

#pragma once

#include <vector>
#include <brkga_mp_ipr/chromosome.hpp>
#include "Instance.h"
#include <lemon/unionfind.h>
#include <set>

namespace dferone::safe_set {

    class Solution {
    public:
        explicit Solution(const Instance &instance, const BRKGA::Chromosome &chromosome);
        [[nodiscard]] double getCost() const;
        [[nodiscard]] bool isFeasible() const;
        [[nodiscard]] std::set<uint> getNodes() const;
        void swap(Graph::Node node);
        [[nodiscard]] Graph::Node getAdjacentNode() const;
        std::pair<uint, uint> countComponents() const;

    private:
        const Instance &instance_;
        Graph::NodeMap<bool> selected_nodes_;
        Graph::EdgeMap<bool> selected_edges_;
        Graph::NodeMap<int> components_;
        std::vector<double> components_weight_;
        double cost_ { 0.0 };
        std::set<Graph::Edge> cut_;
        bool is_feasible_;
    };

} // dferone::safe_set
