#include <iostream>
#include "../include/poker_engine/types.hpp"
#include <iostream>

int main() {
    poker::Deck<poker::FrenchSuitedCard> example(52);
    std::cout << "Running main..." << std::endl;
    for (int i = 0 ; i < 52; i++) {
        std::cout << example.m_deck[i].toString() << std::endl;
    }
    // shuffle deck
    example.shuffle();
    for (int i = 0 ; i < 52; i++) {
        std::cout << example.m_deck[i].toString() << std::endl;
    }
    std::cout << "Main finished. Terminating...";
    return 0;
} // main
