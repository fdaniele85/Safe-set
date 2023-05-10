/*
 * BombRemoval.h
 *
 *  Created on: 10 nov 2021
 *      Author: daniele
 */

#pragma once

#include <mlpalns/DestroyMethod.h>
#include "../entities/Solution.h"

namespace dferone::safe_set {

/// Operator that throws a bomb and destroys everything within a certain radius
class BombRemoval: public mlpalns::DestroyMethod<Solution> {
public:
	/// Constructor
	///
    /// @param instance Instance object
	/// @param distance The maximum distance from the center
	BombRemoval(const Instance &instance, int distance);

	/// Destructor
	~BombRemoval() override = default;

	/// @param sol Solution to destroy
	/// @param mt Random generator
	void destroy_solution(Solution& sol, std::mt19937& mt) override;

	/// @return A cloned object pointer
    [[nodiscard]] std::unique_ptr<DestroyMethod<Solution>> clone() const override;

private:
    /// Instance reference
    const Instance &instance_;

    /// Distance for removing
    int distance_;

    void remove(Solution &sol, Graph::Node node, int distance);
};

} /* namespace dferone::safe_set */
