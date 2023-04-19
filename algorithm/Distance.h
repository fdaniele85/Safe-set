//
// Created by daniele on 13/04/23.
//

#pragma once

#include <brkga_mp_ipr/brkga_mp_ipr.hpp>

namespace dferone::safe_set {

class Distance: public ::BRKGA::DistanceFunctionBase {
    protected:
        double value(const double key) const {
            return key <= 0.5 ? 0.0 : 1.0;
        }

    public:
        explicit Distance() = default;
        ~Distance() override = default;

        double distance(const std::vector<double>& vector1,
                                const std::vector<double>& vector2) override {
            double dist = 0.0;
            for(std::size_t i = 0; i < vector1.size(); ++i)
                dist += std::fabs(value(vector1[i]) - value(vector2[i]));
            return dist;
        }

        bool affectSolution(const double key1, const double key2) override {
            return std::fabs(value(key1) - value(key2)) > 0.0;
        }

        bool affectSolution(std::vector<double>::const_iterator v1_begin,
                                    std::vector<double>::const_iterator v2_begin,
                                    const std::size_t block_size) override {
            for(std::size_t i = 0; i < block_size;
                ++i, ++v1_begin, ++v2_begin) {
                if(std::fabs(value(*v1_begin) - value(*v2_begin)) > 0.0)
                    return true;
            }
            return false;
        }
    };

} // dferone::safe_set
