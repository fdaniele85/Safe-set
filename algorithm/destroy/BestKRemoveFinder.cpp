#include "BestKRemoveFinder.h"

#include <easylogging++.h>
#include <ranges.h>

namespace dferone::safe_set {

    BestKRemoveFinder::BestKRemoveFinder(uint k, GreedyCriterion criterion) :
            k_(k), criterion_(criterion) {
    }

    std::vector<std::unique_ptr<RemovePair>> BestKRemoveFinder::find(const Solution &sol) const {
        const auto &instance = sol.getInstance();
        std::vector<std::unique_ptr<RemovePair>> ret;
        for (auto node_id: sol.getNodes()) {
            auto node = instance.getGraph().nodeFromId(node_id);

            auto score = getScore(sol, node);
            add(ret, node, score);
        }

        return ret;
    }

    double BestKRemoveFinder::getScore(const Solution &sol, Graph::Node node) const {
        if (criterion_ == GreedyCriterion::k_cost) {
            return -sol.getInstance().getCost(node);
        }

        int count = static_cast<int>(sol.countSelectedInEdges(node));
        return count;
    }

//    double BestKInsertionFinder::getRegret(
//            const std::vector<std::unique_ptr<InsertionPair>> &vec) const {
//        double s = 0.0;
//        for (const auto &v: vec) {
//            s += (v->second - vec[0]->second);
//        }
//        return s;
//    }

    void BestKRemoveFinder::add(
            std::vector<std::unique_ptr<RemovePair>> &vec, Graph::Node node, double s) const {
        uint j = 0;
        while (j < vec.size()) {
            if (s < vec[j]->second) {
                break;
            }
            ++j;
        }

        if (j < k_) {
            vec.insert(vec.begin() + j,
                       std::make_unique<RemovePair>(node, s));
        }
    }

} /* namespace dferone::medical_specimens */
