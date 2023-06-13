#pragma once

#include <string>

namespace dferone::safe_set {
    struct Parameters {
        unsigned int seed;
        std::string log_file;
        std::string input_file;
        unsigned int threads{1};
        unsigned int max_iterations{0};
        unsigned int population_size{0};
        unsigned int max_time{0};
        unsigned int max_iterations_wi{0};
        double elite_percentage;
        double mutant_percentage;
        unsigned int elite_parents;
        unsigned int parents;
        unsigned int populations;
        unsigned int pr_iterations;
        unsigned int block_size;
        bool weigthed;
        std::string algorithm;

        Parameters(int argc, char *argv[]);

        std::string extractType;
        double grasp_construction;
    };
}