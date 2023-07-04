//
// Created by daniele on 04/04/23.
//

#pragma once

#include <string>
#include <lemon/smart_graph.h>
#include <boost/numeric/ublas/symmetric.hpp>

namespace dferone::safe_set {

    using Graph = lemon::SmartGraph;

    enum class GreedyCriterion {
        k_numberOfEdges, k_cost
    };

    class Instance {
    public:
        explicit Instance(const std::string &filename, bool weighted);

        const Graph &getGraph() const;

        uint getNumberOfNodes() const;
        std::size_t getInstanceSize() const {
            return getNumberOfNodes();
        }

        double getCost(Graph::Node n) const;
        double getCost(uint n) const;

        bool existsEdge(Graph::Node n1, Graph::Node n2) const;

        friend std::ostream &operator<<(std::ostream &out, const Instance &instance);
        [[nodiscard]] Graph::Node getNode(uint n) const;


    private:
        uint number_of_nodes_;
        uint number_of_edges_;
        Graph* g_;
        Graph::NodeMap<double>* costs_;
        boost::numeric::ublas::symmetric_matrix<bool, boost::numeric::ublas::lower> edges_;
        bool initialize1(const std::string &filename, bool weighted);
        bool initialize2(const std::string &filename, bool weighted);
    };

}