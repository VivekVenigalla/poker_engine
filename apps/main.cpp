#include <iostream>
#include "../include/poker_engine/types.hpp"
#include "../include/poker_engine/evaluator.hpp"
#include <iostream>
#include <bitset>

int main() {
    poker::Deck<> example(52);
    std::cout << "Running main..." << std::endl;
    std::cout << "Resetted Deck" << std::endl;
    for (int i = 0 ; i < 52; i++) {
        std::cout << example.m_deck[i].toString() << std::endl;
    }
    // shuffle deck
    example.shuffle();
    std::cout << "Shuffled Deck" << std::endl;
    for (int i = 0 ; i < 52; i++) {
        std::cout << example.m_deck[i].toString() << std::endl;
    }
    std::cout << "Dealed Cards" << std::endl;
    std::size_t dealAmount = 5;
    std::vector<poker::FrenchSuitedCard> deal2 = example.deal(dealAmount);
    for(poker::Card& card: deal2) {
        std::cout << card.toString() << std::endl;
    }

    std::cout << "Deck after dealing" << std::endl;
    for (int i = 0 ; i < 52; i++) {
        std::cout << example.m_deck[i].toString() << std::endl;
    }

    poker::HandEvaluator<poker::FrenchSuitedCard>::evaluate5(deal2);

    std::cout << "Main finished. Terminating..." << std::endl;
    return 0;
} // main
