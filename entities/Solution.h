//
// Created by daniele on 21/04/23.
//

#pragma once

#include <vector>
#include <brkga_mp_ipr/chromosome.hpp>
#include "Instance.h"
#include <lemon/unionfind.h>
#include <set>
#include <json.hpp>
#include <ranges>

namespace dferone::safe_set {

    class Solution {
    public:
        explicit Solution(const Instance &instance, const BRKGA::Chromosome &chromosome);
        explicit Solution(const Instance &instance);
        [[nodiscard]] double getCost() const;
        [[nodiscard]] bool isFeasible() const;

        const Instance &getInstance() const;

        [[nodiscard]] std::set<uint> getNodes() const;
        void swap(Graph::Node node);
        void swap(uint node) {
            swap(instance_.getGraph().nodeFromId(node));
        }
        [[nodiscard]] Graph::Node getAdjacentNode() const;
        [[nodiscard]] std::pair<uint, uint> countComponents() const;
        Solution &operator=(const Solution &other);
        Solution(const Solution &other);
        [[nodiscard]] double getDistance() const { return getCost(); }

        [[nodiscard]] auto getAdjacentNodes() const {
            const auto &g = instance_.getGraph();

            auto getUnselectedNodes = [this, &g](Graph::Edge edge) {
                return (selected_nodes_[g.u(edge)] ? g.v(edge) : g.u(edge));
            };

            return cut_ | std::views::transform(getUnselectedNodes);
        }

        bool isSelected(Graph::Edge edge) const;
        bool isSelected(Graph::Node node) const;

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

    inline void to_json(nlohmann::json &js, const Solution &ms) {
        js["cost"] = ms.getCost();
        js["nodes"] = ms.getNodes();
        js["feasible"] = ms.isFeasible();
        js["components"] = ms.countComponents();
    }


} // dferone::safe_set
