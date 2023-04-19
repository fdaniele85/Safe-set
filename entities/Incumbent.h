#pragma once

#include <json.hpp>

namespace dferone::safe_set {

struct Incumbent {
    Incumbent(double c, double t) : cost(c), time(t) {}
	double cost;
	double time;
};

inline void to_json(nlohmann::json &js, const Incumbent &ms) {
	js["cost"] = ms.cost;
	js["time"] = ms.time;
}

} /* namespace dferone */
