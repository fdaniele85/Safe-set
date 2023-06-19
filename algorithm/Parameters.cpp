#include "Parameters.h"

#include "easylogging++.h"
#include <docopt.h>

namespace dferone::safe_set {
    Parameters::Parameters(int argc, char *argv[]) {
        static const char USAGE[] =
                R"(Safe set.

    Usage:
        safe_set [options] (--max-iterations=<max_iterations> | --max-time=<max_time> | --max-iterations-wi=<max_iterations-wi>)... FILE
        safe_set (-h | --help)
        safe_set (--version)

    Options:
        -h --help                               Show this screen.
        --log-file LOGFILE                      Log file [default: /tmp/safe_set.log].
        -s <seed>, --seed <seed>                Seed [default: 0].
        -t <threads>, --threads <threads>       Number of threads [default: 1]
        --population_size <population_size>     Population size [default: 200]
        --elite <elite_percentage>              Elite percentage in (0, 1) [default: 0.25]
        --mutant <mutant_percentage>            Elite percentage in (0, 1) [default: 0.1]
        --elite-parents <elite_parents>         Number of parents in elite population [default: 2]
        --parents <parents>                     Number of total parents [default: 3]
        --populations <populations>             Number of populations [default: 2]
        --pr-iterations <arg>                   Number of iterations between Path-Relinking [default: 50]
        --block-size <arg>                      Block size for Path-Relinking [default: 1]
        --unweighted                            The instances are not weighted
        -a <algorithm>, --alg <algorithm>       Algorithm [default: alns].
        --extraction <extraction>               Extraction type for GRASP, it can be rcl/hbss [default: rcl]
        --grasp-construction <arg>              GRSAP construction parameter

    Required at least one of:
        --max-iterations <max_iterations>           Maximum number of iterations
        --max-time <max_time>                       Maximum time in seconds
        --max-iterations-wi <max_iterations_wi>     Maximum number of iterations without improvement
)";

        std::map<std::string, docopt::value> args
                = docopt::docopt(USAGE,
                                 {argv + 1, argv + argc},
                                 true,               // show help if requested
                                 "safe_set v0.0.1");  // version string

#ifndef NDEBUG
        for (auto arg : args) {
            std::cout << arg.first << "->" << arg.second << "\n";
        }
#endif

        log_file = args["--log-file"].asString();
        input_file = args["FILE"].asString();
        seed = args["--seed"].asLong();
        threads = args["--threads"].asLong();
        population_size = args["--population_size"].asLong();
        elite_parents = args["--elite-parents"].asLong();
        parents = args["--parents"].asLong();
        populations = args["--populations"].asLong();
        pr_iterations = args["--pr-iterations"].asLong();
        block_size = args["--block-size"].asLong();
        weigthed = !(args["--unweighted"].asBool());
        algorithm = args["--alg"].asString();
        extractType = args["--extraction"].asString();
        if (args["--grasp-construction"].isString()) {
            grasp_construction = std::stod(args["--grasp-construction"].asString());
        } else {
            grasp_construction = -1;
        }

        if (args["--max-iterations"].asStringList().size() > 0) {
            max_iterations = std::stoi(args["--max-iterations"].asStringList()[0]);
        }
        if (args["--max-iterations-wi"].asStringList().size() > 0) {
            max_iterations_wi = std::stoi(args["--max-iterations-wi"].asStringList()[0]);
        }
        if (args["--max-time"].asStringList().size() > 0) {
            max_time = std::stoi(args["--max-time"].asStringList()[0]);
        }

        elite_percentage = std::stod(args["--elite"].asString());
        mutant_percentage = std::stod(args["--mutant"].asString());

        if (elite_percentage <= 0.0 || elite_percentage >= 1.0) {
            std::cerr << "Elite percentage must be in (0, 1).\n" << USAGE << '\n';
            exit(255);
        }

        if (mutant_percentage <= 0.0 || mutant_percentage >= 1.0) {
            std::cerr << "Mutant percentage must be in (0, 1).\n" << USAGE << '\n';
            exit(255);
        }

        if (elite_percentage + mutant_percentage > 1.0) {
            std::cerr << "Mutant percentage + elite percentage must be lower or equal than 1.\n" << USAGE << '\n';
            exit(255);
        }

        if (algorithm != "alns" && algorithm != "brkga") {
            if (grasp_construction < 0 || grasp_construction > 1) {
                std::cerr << "--grasp-construction must be in [0, 1] with GRASP algorithm\n";
                exit(255);
            }
        }
    }
}