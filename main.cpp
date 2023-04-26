#include <iostream>

#include "entities/Instance.h"
#include <easylogging++.h>
#include "algorithm/Decoder.h"
#include "algorithm/Parameters.h"
#include "algorithm/BRKGA.h"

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

int main(int argc, char *argv[]) {

//    for(auto const& arg : args) {
//        std::cout << arg.first <<  "->" << arg.second << std::endl;
//    }

    dferone::safe_set::Parameters par(argc, argv);
    LOG(INFO) << "Threads: " << par.threads;
    configureLogging(par.log_file);
    std::ostringstream ss;
    for (int i = 0; i < argc; ++i) {
        ss << argv[i] << ' ';
    }
    LOG(INFO) << ss.str();
    dferone::safe_set::Instance instance(par.input_file, par.weigthed);

    dferone::safe_set::BRKGA brkga(instance, par);
    auto ret = brkga.solve();
    std::cout << ret << '\n';
    LOG(INFO) << "Final cost " << ret["solution"]["cost"] << " in " << ret["time"]["wall"] << " seconds";

    return 0;
}
