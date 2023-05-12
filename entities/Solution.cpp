//
// Created by daniele on 21/04/23.
//

#include "Solution.h"

#include <ranges.h>
#include <easylogging++.h>
#include <lemon/connectivity.h>

namespace dferone::safe_set {
    Solution::Solution(const Instance &instance, const BRKGA::Chromosome &chromosome) : instance_(instance),
                                                                                        selected_nodes_(
                                                                                                instance.getGraph(),
                                                                                                false), selected_edges_(
                    instance.getGraph(), false),
                                                                                        components_(
                                                                                                instance.getGraph()),
                                                                                        selected_nodes_fs_(
                                                                                                instance.getNumberOfNodes()) {
        is_feasible_ = false;

        const auto &graph = instance_.getGraph();
        for (uint i = 0; i < chromosome.size(); ++i) {
            auto node = graph.nodeFromId(i);

            if (chromosome[i] <= 0.5) {
                selected_nodes_[node] = true;
                selected_nodes_fs_.add(i);
                cost_ += instance_.getCost(node);
                is_feasible_ = true;
            }
        }

        for (auto e: dferone::ranges::edges(graph)) {
            auto u = graph.u(e);
            auto v = graph.v(e);

            if (selected_nodes_[u] == selected_nodes_[v]) {
                selected_edges_[e] = true;
            } else {
                cut_.insert(e);
            }
        }

        auto filtered = lemon::filterEdges(graph, selected_edges_);
        auto n_of_comp = lemon::connectedComponents(filtered, components_);

        components_weight_.resize(n_of_comp, 0.0);

        for (auto node: dferone::ranges::nodes(graph)) {
            components_weight_[components_[node]] += instance_.getCost(node);
        }

        for (auto edge: cut_) {
            auto u = graph.u(edge);
            auto v = graph.v(edge);
            if (selected_nodes_[u]) {
                if (components_weight_[components_[u]] < components_weight_[components_[v]]) {
                    is_feasible_ = false;
                }
            } else if (components_weight_[components_[v]] < components_weight_[components_[u]]) {
                is_feasible_ = false;
            }
        }
    }

    Solution::Solution(const Instance &instance) : instance_(instance),
                                                   selected_nodes_(
                                                           instance.getGraph(),
                                                           false), selected_edges_(
                    instance.getGraph(), true),
                                                   components_(
                                                           instance.getGraph()), is_feasible_(false),
                                                   selected_nodes_fs_(instance.getNumberOfNodes()) {
    }

    double Solution::getCost() const {
        if (is_feasible_) {
            return cost_;
        }

        return std::numeric_limits<double>::infinity();
    }

    bool Solution::isFeasible() const {
        return is_feasible_;
    }

    const dferone::containers::FiniteSet<uint> &Solution::getNodes() const {
        return selected_nodes_fs_;
    }

    void Solution::swap(Graph::Node node) {
        const auto &g = instance_.getGraph();
        selected_nodes_[node] = !selected_nodes_[node];
        if (selected_nodes_[node]) {
            selected_nodes_fs_.add(g.id(node));
            cost_ += instance_.getCost(node);
        } else {
            selected_nodes_fs_.remove(g.id(node));
            cost_ -= instance_.getCost(node);
        }

        for (Graph::IncEdgeIt e(g, node); e != lemon::INVALID; ++e) {
            auto u = g.u(e);
            auto v = g.v(e);

            selected_edges_[e] = (selected_nodes_[u] == selected_nodes_[v]);
            if (selected_edges_[e]) {
                cut_.erase(e);
            } else {
                cut_.insert(e);
            }
        }

        auto filtered = lemon::filterEdges(g, selected_edges_);
        auto n_of_comp = lemon::connectedComponents(filtered, components_);

        components_weight_.resize(n_of_comp);
        std::ranges::fill(components_weight_, 0.0);

        is_feasible_ = false;
        for (auto node: dferone::ranges::nodes(g)) {
            components_weight_[components_[node]] += instance_.getCost(node);
            if (selected_nodes_[node]) {
                is_feasible_ = true;
            }
        }

        for (auto edge: cut_) {
            auto u = g.u(edge);
            auto v = g.v(edge);
            if (selected_nodes_[u]) {
                if (components_weight_[components_[u]] < components_weight_[components_[v]]) {
                    is_feasible_ = false;
                }
            } else if (components_weight_[components_[v]] < components_weight_[components_[u]]) {
                is_feasible_ = false;
            }
        }


    }

    Graph::Node Solution::getAdjacentNode() const {
        const auto &g = instance_.getGraph();
        Graph::Node best = lemon::INVALID;
        uint best_count = 0;

        auto getUnselectedNodes = [this, &g](Graph::Edge edge) {
            return (selected_nodes_[g.u(edge)] ? g.v(edge) : g.u(edge));
        };

        for (auto node: cut_ | std::views::transform(getUnselectedNodes)) {
            uint count = 0;
            for (Graph::IncEdgeIt e(g, node); e != lemon::INVALID; ++e) {
                if (selected_edges_[e]) {
                    ++count;
                }
            }
            if (count > best_count) {
                best_count = count;
                best = node;
            }
        }

        return best;
    }

    std::pair<uint, uint> Solution::countComponents() const {
        std::set<int> in, out;
        const auto &g = instance_.getGraph();
        for (auto node: dferone::ranges::nodes(g)) {
            if (selected_nodes_[node]) {
                in.insert(components_[node]);
            } else {
                out.insert(components_[node]);
            }
        }

        return std::make_pair(in.size(), out.size());
    }

    Solution &Solution::operator=(const Solution &other) {
        for (auto node: dferone::ranges::nodes(instance_.getGraph())) {
            selected_nodes_[node] = other.selected_nodes_[node];
            components_[node] = other.components_[node];
        }
        for (auto edge: dferone::ranges::edges(instance_.getGraph())) {
            selected_edges_[edge] = other.selected_edges_[edge];
        }
        components_weight_ = other.components_weight_;
        cost_ = other.cost_;
        cut_ = other.cut_;
        is_feasible_ = other.is_feasible_;
        selected_nodes_fs_ = other.selected_nodes_fs_;
        return *this;
    }

    Solution::Solution(const Solution &other) : instance_(other.instance_), selected_nodes_(instance_.getGraph()),
                                                selected_edges_(instance_.getGraph()),
                                                components_(instance_.getGraph()), selected_nodes_fs_(instance_.getNumberOfNodes()) {
        for (auto node: dferone::ranges::nodes(instance_.getGraph())) {
            selected_nodes_[node] = other.selected_nodes_[node];
            components_[node] = other.components_[node];
        }
        for (auto edge: dferone::ranges::edges(instance_.getGraph())) {
            selected_edges_[edge] = other.selected_edges_[edge];
        }
        components_weight_ = other.components_weight_;
        cost_ = other.cost_;
        cut_ = other.cut_;
        is_feasible_ = other.is_feasible_;
        selected_nodes_fs_ = other.selected_nodes_fs_;
    }

    const Instance &Solution::getInstance() const {
        return instance_;
    }

    bool Solution::isSelected(Graph::Edge edge) const {
        return selected_edges_[edge];
    }

    bool Solution::isSelected(Graph::Node node) const {
        return selected_nodes_[node];
    }

    uint Solution::countSelectedInEdges(Graph::Node node) const {
        uint count = 0;
        for (Graph::IncEdgeIt e(instance_.getGraph(), node); e != lemon::INVALID; ++e) {
            if (isSelected(e)) {
                ++count;
            }
        }
        return count;
    }

    uint Solution::countSelectedInEdges(uint node) const {
        return countSelectedInEdges(instance_.getGraph().nodeFromId(node));
    }

    void Solution::debug(const std::string &filename) const {
        std::ofstream out(filename);

        out << "edges";
        for (auto edge : dferone::ranges::edges(instance_.getGraph())) {
            auto u = instance_.getGraph().id(instance_.getGraph().u(edge));
            auto v = instance_.getGraph().id(instance_.getGraph().v(edge));
            auto id = instance_.getGraph().id(edge);
            out << ",(" << id << "; " << u << "; " << v << ")";
        }

        out << "\nselected_nodes_fs_";
        for (auto node : selected_nodes_fs_) {
            out << "," << node;
        }
        out << "\nselected_nodes";
        for (auto node : dferone::ranges::nodes(instance_.getGraph())) {
            if (selected_nodes_[node]) {
                out << "," << instance_.getGraph().id(node);
            }
        }
        out << "\ncut_";
        for (auto edge : cut_) {
            auto u = instance_.getGraph().id(instance_.getGraph().u(edge));
            auto v = instance_.getGraph().id(instance_.getGraph().v(edge));
            auto min = std::min(u, v);
            auto max = std::max(u, v);
            out << ",(" << min << "; " << max << ")";
        }
        out << "\nselected_edges_";
        for (auto edge : dferone::ranges::edges(instance_.getGraph())) {
            auto u = instance_.getGraph().id(instance_.getGraph().u(edge));
            auto v = instance_.getGraph().id(instance_.getGraph().v(edge));
            auto min = std::min(u, v);
            auto max = std::max(u, v);
            if (selected_edges_[edge]) {
                out << ",(" << min << "; " << max << ")";
            }
        }

        out << "\nis_feasible_," << is_feasible_ << "\ncost_," << cost_ << "\n";


        out << "\n";
    }

} // dferone::safe_set