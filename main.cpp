#include <iostream>

#include "entities/Instance.h"
#include <easylogging++.h>
#include "algorithm/ALNS.h"
#include "algorithm/Parameters.h"
#include "algorithm/BRKGA.h"
#include "algorithm/grasp/GRASP.h"
#include <sstream>

INITIALIZE_EASYLOGGINGPP

inline void configureLogging(const std::string &log_file) {
    el::Configurations conf;
    conf.setGlobally(el::ConfigurationType::Filename, log_file);
    conf.setGlobally(el::ConfigurationType::Enabled, "true");
    conf.setGlobally(el::ConfigurationType::ToFile, "true");
    conf.setGlobally(el::ConfigurationType::ToStandardOutput, "false");
    conf.setGlobally(el::ConfigurationType::Format, "%datetime %level %msg");
    conf.set(el::Level::Verbose, el::ConfigurationType::ToStandardOutput,
             "false");
    conf.set(el::Level::Verbose, el::ConfigurationType::ToFile, "true");
    conf.set(el::Level::Fatal, el::ConfigurationType::ToStandardOutput, "true");

#ifndef NDEBUG
    conf.set(el::Level::Debug, el::ConfigurationType::ToStandardOutput, "true");
    conf.set(el::Level::Info, el::ConfigurationType::ToStandardOutput, "true");
    conf.set(el::Level::Verbose, el::ConfigurationType::ToStandardOutput,
             "true");
#else
    conf.set(el::Level::Debug, el::ConfigurationType::Enabled, "false");
#endif
    // Reconfigure single logger
    el::Loggers::reconfigureLogger("default", conf);
}

void exactSolving(dferone::safe_set::Solution &sol, uint index, double target) {
    if (index < sol.getInstance().getNumberOfNodes()) {
        sol.swap(index);
        LOG_EVERY_N(5000, INFO) << sol.getNodes();
        if (sol.getCost() == target) {
            std::cout << sol.getNodes() << " -> " << sol.getCost() << "\n";
        } else if (sol.getRealCost() < target) {
            exactSolving(sol, index + 1, target);
        }
        sol.swap(index);
        exactSolving(sol, index + 1, target);
    }
}

int main(int argc, char *argv[]) {

//    for(auto const& arg : args) {
//        std::cout << arg.first <<  "->" << arg.second << std::endl;
//    }


    dferone::safe_set::Parameters par(argc, argv);
    configureLogging(par.log_file);
    std::ostringstream ss;
    for (int i = 0; i < argc; ++i) {
        ss << argv[i] << ' ';
    }
    LOG(INFO) << ss.str();
    dferone::safe_set::Instance instance(par.input_file, par.weigthed);

    if (par.algorithm == "brkga") {
        dferone::safe_set::BRKGA brkga(instance, par);
        auto ret = brkga.solve();
        std::cout << ret << '\n';
        LOG(INFO) << "Final cost " << ret["solution"]["cost"] << " in " << ret["time"]["wall"] << " seconds";
    } else if (par.algorithm == "grasp") {
        dferone::safe_set::tocoho::GRASP g(instance, par);
        auto ret = g.grasp();
        std::cout << ret << '\n';
    } else {
        dferone::safe_set::ALNS alns(instance, par);
        auto ret = alns.solve();
        std::cout << ret << '\n';
        LOG(INFO) << "Final cost " << ret["solution"]["cost"] << " in " << ret["time"]["wall"] << " seconds";
    };

    return 0;
}
