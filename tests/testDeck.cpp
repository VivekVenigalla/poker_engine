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