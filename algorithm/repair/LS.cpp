//
// Created by daniele on 09/05/23.
//

#include "LS.h"
#include <ranges.h>
#include <easylogging++.h>

namespace dferone::safe_set {
    void LS::repair_solution(Solution &sol, std::mt19937 &mt) {
        bool modified = true;
        while (modified) {
            modified = false;

            auto cost = sol.getCost();
            for (auto in : sol.getNodes()) {
                sol.swap(in);
                for (auto out : dferone::ranges::nodes(instance_.getGraph())) {
                    if (sol.isSelected(out) || instance_.getGraph().id(out) == in) {
                        continue;
                    }

                    sol.swap(out);

                    if (sol.getCost() < cost) {
                        LOG(INFO) << "Scambio " << in << " e " << instance_.getGraph().id(out) << " passando da " << cost << " a " << sol.getCost();
                        modified = true;
                        break;
                    }

                    sol.swap(out);

                }

                if (modified) {
                    break;
                }

                sol.swap(in);
            }
        }

        LOG(INFO) << "Costo finale dopo la LS: " << sol.getCost();
    }
} // dferone::safe_set