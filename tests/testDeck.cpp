#include <gtest/gtest.h>
#include "poker_engine/types.hpp"
#include <stdexcept>

TEST(DeckTest, DeckConstructorDefaultArgument) {
    poker::Deck<> deck1;
    poker::Deck<> deck2(52);
    EXPECT_EQ(deck1, deck2);
}

TEST(DeckTest, CardToStringSimpleTest) {
    poker::Deck<> check(52);
    EXPECT_EQ(check.m_deck.at(4).toString(), "5 of clubs");
}

// Test if invalid indices give a out of bounds exception
TEST(DeckTest, DeckConstructorExceptionHandling) {
    EXPECT_THROW(poker::Deck<>(65), std::out_of_range);
}

// Test if rng is deterministic with set seed
TEST(DeckTest, DeckShuffleDeterminnistic) {
    // generate random seed
    std::random_device rng;
    unsigned int seed = rng();
    std::mt19937 gen1(seed); 
    std::mt19937 gen2(seed);

    // create the decks
    poker::Deck<> deck1(52);
    poker::Deck<> deck2(52);

    // shuffle the decks
    deck1.shuffle(gen1);
    deck2.shuffle(gen2);
    EXPECT_EQ(deck1.m_deck, deck2.m_deck);
}

// Test if the shuffling is fair(every card has a equal chance to be the first)
TEST(DeckTest, DeckFairShuffle) {
    poker::Deck<> deck(52);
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

// Test dealing cards
TEST(DeckTest, DeckDealing) {
    poker::Deck<> deck(52);

    deck.shuffle();
    // expected values
    poker::FrenchSuitedCard firstCard = deck.m_deck.at(0);
    poker::FrenchSuitedCard secondCard = deck.m_deck.at(1);
    std::size_t numCards = 1;
    
    std::vector<poker::FrenchSuitedCard> dealtCard = deck.deal(numCards);
    
    EXPECT_EQ(dealtCard.size(), 1);
    EXPECT_EQ(dealtCard.at(0), firstCard);
    EXPECT_EQ(deck.m_deck.size(), 51);
    EXPECT_EQ(deck.m_deck.at(0), secondCard);
}

TEST(DeckTest, DeckDealingExceptionHandling) {
    poker::Deck<> deck(52);
    std::size_t numCards = 53;

    deck.shuffle();
    EXPECT_THROW(deck.deal(numCards), std::out_of_range);

    numCards = 52;
    deck.deal(numCards);
    numCards = 1;
    EXPECT_THROW(deck.deal(numCards), std::out_of_range);
}