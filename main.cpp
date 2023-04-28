#include <iostream>

#include "entities/Instance.h"
#include <easylogging++.h>
#include "algorithm/ALNS.h"
#include "algorithm/Parameters.h"
#include "algorithm/BRKGA.h"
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

void printCombinations(const std::vector<int>& numbers, unsigned size, std::vector<int>& line) {
    for (unsigned i = 0; i < numbers.size(); i++) {
        line.push_back(numbers[i]);
        if (size <= 1) { // Condition that prevents infinite loop in recursion
            for (const auto& j : line)
                std::cout << j << ","; // Simplified print to keep code shorter
            std::cout << std::endl;
            line.erase(line.end() - 1);
        } else {
            printCombinations(numbers, size - 1, line); // Recursion happens here
            line.erase(line.end() - 1);
        }
    }
}

int main(int argc, char *argv[]) {

//    for(auto const& arg : args) {
//        std::cout << arg.first <<  "->" << arg.second << std::endl;
//    }


// TODO aggiungere nodo successivo fino a che non è ammissibile e poi fare backtrack appena diventa ammissibile

    dferone::safe_set::Parameters par(argc, argv);
    configureLogging(par.log_file);
    std::ostringstream ss;
    for (int i = 0; i < argc; ++i) {
        ss << argv[i] << ' ';
    }
    LOG(INFO) << ss.str();
    dferone::safe_set::Instance instance(par.input_file, par.weigthed);

    std::vector<int> numbers = {0, 1};
    unsigned size = instance.getNumberOfNodes();
    std::vector<int> line;
    printCombinations(numbers, size, line);
    exit(1);

    auto target = 716;

    std::vector<std::vector<int>> tabella(instance.getNumberOfNodes()+1);
    for (uint i = 0; i <= instance.getNumberOfNodes(); ++i) {
        tabella[i] = std::vector<int>(target+1);
        tabella[i][0] = 0;
    }
    for (uint j = 1; j <= target; ++j) {
        tabella[0][j] = 0;
    }

    for (uint i = 1; i <= instance.getNumberOfNodes(); ++i) {
        for (uint j = 1; j <= target; ++j) {
            if (instance.getCost(i-1) > j) {
                tabella[i][j] = tabella[i-1][j];
            } else {
                tabella[i][j] = std::max(tabella[i-1][j], static_cast<int>(instance.getCost(i-1) + tabella[i-1][j-instance.getCost(i-1)]));
            }
        }
    }

    std::set<uint> sol;
    auto i =instance.getNumberOfNodes();
    auto j= target;
    while (i > 0) {
        if (tabella[i][j] > tabella[i-1][j]) {
            sol.insert(i-1);
            j -= instance.getCost(i-1);
        }   --i;

    }

    ss.str("");
    for (auto node : sol) {
        ss << node << ", ";
    }
    LOG(INFO) << ss.str();
    //exit(1);

    std::vector<double> ch(instance.getNumberOfNodes(), 0.9);
    for (auto n : sol) {
        ch[n] = 0.1;
    }

    dferone::safe_set::Decoder d(instance);
    LOG(INFO) << d.decode(ch, false);
    exit(1);


    if (par.algorithm == "brkga") {
        dferone::safe_set::BRKGA brkga(instance, par);
        auto ret = brkga.solve();
        std::cout << ret << '\n';
        LOG(INFO) << "Final cost " << ret["solution"]["cost"] << " in " << ret["time"]["wall"] << " seconds";
    } else {
        dferone::safe_set::ALNS alns(instance, par);
        auto ret = alns.solve();
        std::cout << ret << '\n';
        LOG(INFO) << "Final cost " << ret["solution"]["cost"] << " in " << ret["time"]["wall"] << " seconds";
    };

    return 0;
}
