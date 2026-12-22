#include <iostream>
#include "../include/poker_engine/types.hpp"
#include <iostream>

int main() {
    Card check(26);
    Deck example(52);
    std::cout << "Running main..." << std::endl;
    std::cout << check.toString() << std::endl;
    for (int i = 0 ; i < 52; i++) {
        std::cout << example.m_deck[i].toString() << std::endl;
    }
    
    std::cout << "Main finished. Terminating...";
    return 0;
} // main
