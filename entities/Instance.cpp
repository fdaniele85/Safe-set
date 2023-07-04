//
// Created by daniele on 04/04/23.
//

#include "Instance.h"

#include <fstream>
#include <sstream>
#include <ranges.h>
#include <easylogging++.h>

namespace dferone::safe_set {
    using namespace std;

    Instance::Instance(const string &filename, bool weighted) : g_(new Graph()), costs_(new Graph::NodeMap<double>(*g_, 0.0)) {
        if (!initialize1(filename, weighted)) {
            initialize2(filename, weighted);
        }
    }

    bool Instance::initialize1(const std::string &filename, bool weighted) {
        try {
            ifstream infile(filename);
            uint s, t;
            double cost;
            infile >> number_of_nodes_;
            infile >> number_of_edges_;
            if (number_of_edges_ == 0) {
                return false;
            }
            edges_.resize(number_of_nodes_);
            for (uint i = 0; i < number_of_nodes_; ++i) {
                g_->addNode();
            }
            for (uint i = 0; i < number_of_edges_; ++i) {
                infile >> s >> t;
                g_->addEdge(g_->nodeFromId(s), g_->nodeFromId(t));
                edges_(s, t) = true;
            }
            for (uint i = 0; i < number_of_nodes_; ++i) {
                infile >> cost;
                if (!weighted) {
                    cost = 1;
                }
                (*costs_)[g_->nodeFromId(i)] = cost;
            }
        }
        catch (std::exception &e) {
            return false;
        }
        return true;
    }

    bool Instance::initialize2(const std::string &filename, bool weighted) {
            ifstream infile(filename);
            std::string line;
        char temp;
        std::getline(infile, line);
        std::istringstream iss(line);

        uint s, t;
            double cost;
        iss >> number_of_nodes_;
            number_of_edges_ = 0;
            for (uint i = 0; i < number_of_nodes_; ++i) {
                g_->addNode();
            }
        for (uint i = 0; i < number_of_nodes_; ++i) {
            std::getline(infile, line);
            std::istringstream iss(line);
            iss >> s;
            iss >> temp;
            while (iss >> t) {
                ++number_of_edges_;
                g_->addEdge(g_->nodeFromId(s), g_->nodeFromId(t));
            }
        }

            for (uint i = 0; i < number_of_nodes_; ++i) {
                std::getline(infile, line);
                std::istringstream iss(line);
                iss >> s >> temp >> cost;
                if (!weighted) {
                    cost = 1;
                }
                (*costs_)[g_->nodeFromId(i)] = cost;
            }

            edges_.resize(number_of_edges_);
            for (auto edge : dferone::ranges::edges(*g_)) {
                auto u = g_->id(g_->u(edge));
                auto v = g_->id(g_->v(edge));
                edges_(u, v) = true;
            }

            return true;
    }

    const Graph &Instance::getGraph() const {
        return *g_;
    }

    double Instance::getCost(Graph::Node node) const {
        return (*costs_)[node];
    }


    uint Instance::getNumberOfNodes() const {
        return number_of_nodes_;
    }

    bool Instance::existsEdge(Graph::Node n1, Graph::Node n2) const {
        return edges_(g_->id(n1), g_->id(n2));
    }

    std::ostream &operator<<(std::ostream &out, const Instance &instance) {
        out << "Costs: [";
        for (uint i = 0; i < instance.number_of_nodes_; ++i) {
            if (i > 0) {
                out << ", ";
            }
            out << (*(instance.costs_))[instance.g_->nodeFromId(i)];
        }
        out << "]\nEdges: {";
        bool primo = true;
        for (auto edge: dferone::ranges::edges(*instance.g_)) {
            if (!primo) {
                out << ", ";
            }
            out << '(' << instance.g_->id(instance.g_->u(edge)) << ", " << instance.g_->id(instance.g_->v(edge)) << ')';
            primo = false;
        }
        return out << "}";
    }

    double Instance::getCost(uint n) const {
        return getCost(g_->nodeFromId(n));
    }

    [[nodiscard]] Graph::Node Instance::getNode(uint n) const {
        return g_->nodeFromId(n);
    }
}