#include <gtest/gtest.h>
#include "poker_engine/types.hpp"
#include "poker_engine/evaluator.hpp"
#include <stdexcept>

TEST(EvaluatorTest, EvaluatorExceptionHandling) {
    poker::Deck<> deck;
    std::vector<poker::FrenchSuitedCard> hand6 = deck.deal(6);
    EXPECT_THROW(poker::HandEvaluator<poker::FrenchSuitedCard>::evaluate5(hand6), std::invalid_argument);
    std::vector<poker::FrenchSuitedCard> hand5 = deck.deal(5);
    EXPECT_NO_THROW(poker::HandEvaluator<poker::FrenchSuitedCard>::evaluate5(hand5));
}
