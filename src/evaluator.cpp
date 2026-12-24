#include "../include/poker_engine/evaluator.hpp"

namespace poker {
	auto HandEvaluator<FrenchSuitedCard>::evaluate5(const std::vector<FrenchSuitedCard>& hand) -> std::uint32_t {
		// check argument specifications(hand.size() == 5)
		if (hand.size() != 5) {
			throw std::invalid_argument("Hand is not 5 cards long");
		}

		std::uint64_t combinedBitMask;
		for (const auto& card : hand) {
			// this adds in all of the hands into one bitmask(so all cards are considered at once);
			combinedBitMask |= card.m_bitmask;
		}

		// hand evaluation goes here

		// default return value
		return 0;
	}
}

