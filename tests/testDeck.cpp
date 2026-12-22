#include <gtest/gtest.h>
#include "poker_engine/types.hpp"
#include <stdexcept>

TEST(DeckTest, CardToStringSimpleTest) {
    poker::Deck<poker::FrenchSuitedCard> check(52);
    EXPECT_EQ(check.m_deck.at(4).toString(), "5 of clubs");
}

// Test if invalid indices give a out of bounds exception
TEST(DeckTest, DeckConstructorExceptionHandling) {
    EXPECT_THROW(poker::Deck<poker::FrenchSuitedCard>(65), std::out_of_range);
}

// Test if rng is deterministic with set seed
TEST(DeckTest, DeckShuffleDeterminnistic) {
    // generate random seed
    std::random_device rng;
    unsigned int seed = rng();
    std::mt19937 gen1(seed); 
    std::mt19937 gen2(seed);

    // create the decks
    poker::Deck<poker::FrenchSuitedCard> deck1(52);
    poker::Deck<poker::FrenchSuitedCard> deck2(52);

    // shuffle the decks
    deck1.shuffle(gen1);
    deck2.shuffle(gen2);
    EXPECT_EQ(deck1.m_deck, deck2.m_deck);
}

// Test if the shuffling is fair(every card has a equal chance to be the first)
TEST(DeckTest, DeckFairShuffle) {
    poker::Deck<poker::FrenchSuitedCard> deck(52);
    std::random_device rng;
    std::mt19937 gen(rng());
    std::uint64_t freq[52] = {}; // set all elements to 0

    constexpr std::uint64_t iterations = 520000; // expected 10000 per card

    // since unsigned allows wrapping around, UINT64_MAX + 1 = 0
    for (std::uint64_t i = 0; i < iterations; i++) {
        // shuffle deck and get first value
        deck.shuffle(gen);
        poker::Card& firstCard = deck.m_deck.at(0);

        // increment frequency
        freq[std::countr_zero(firstCard.m_bitmask)]++;
    }

    // check each freq an expect a margin of error of 10%
    for(std::uint64_t temp : freq) {
        EXPECT_NEAR(temp, 10000, 1000);
    }
}