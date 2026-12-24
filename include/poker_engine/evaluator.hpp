#pragma once

#include "./types.hpp"

namespace poker {
	template<strictly_derived_from<Card> DerivedCardClass>
	struct HandEvaluator {
		// this will always evaluate to false for any card class to avoid usage of the base class
		static_assert(sizeof(DerivedCardClass) == 0, "No Evaluator specialization for this class");
	};

	template<>
	struct HandEvaluator<FrenchSuitedCard> {
		static auto evaluate5(const std::vector<FrenchSuitedCard>& hand) -> std::uint32_t;
	};
}