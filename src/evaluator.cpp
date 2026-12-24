#include "../include/poker_engine/evaluator.hpp"
#include <bitset> // for debugging purposes
#include <iostream>
#include <algorithm>

namespace poker {
	auto HandEvaluator<FrenchSuitedCard>::evaluate5(const std::vector<FrenchSuitedCard>& hand) -> std::uint32_t {
		// check argument specifications(hand.size() == 5)
		if (hand.size() != 5) {
			throw std::invalid_argument("Hand is not 5 cards long");
		}

		//std::uint64_t combinedBitMask = 0;
		/**for (const auto& card : hand) {
			// this adds in all of the hands into one bitmask(so all cards are considered at once);
			combinedBitMask |= card.m_bitmask;
		}*/

		// the above approach may be more time consuming to code but is more memory efficient

		std:array<int, 5> suits;
		std::array<int, 5> ranks;
		for(int i = 0; i < hand.size(); i++) {
			int bitIndex = std::countr_zero(hand[i]);
			suits[i] = bitIndex / 13;
			ranks[i] = bitIndex % 13;
			std::cout << "Card : " hand[i].toString << std::endl;
		}

		int actualHand;

		// sort both suits and ranks for easier analysis
		std::sort(suits.begin(), suits.end());
		std::sort(ranks.begin(), ranks.end());
		// hand evaluation goes here

		// std::cout << std::bitset<64>(combinedBitMask) << std::endl;

		

		// default return value
		return 0;
	}
}

