#include "../include/poker_engine/types.hpp"
#include <array>
#include <bit>
#include <iostream>

Card::Card(int a) {
    this->bitmask = 0;
    this->bitmask |= (1ULL << a);
}

auto Card::getValue() const -> std::string {
    std::string face;

    const int idx = static_cast<int>(std::countr_zero(this->bitmask));
    const int rank = (idx) % 13;
    std::cout << std::countr_zero(this->bitmask) << " check" << std::endl;
    const int suit = idx / 13;
    switch (rank) {
    case 0:
        face += "A of ";
        break;
    case 10:
        face += "J of ";
        break;
    case 11:
        face += "Q of ";
        break;
    case 12:
        face += "K of ";
        break;
    default:
        face += std::to_string(rank + 1);
        face += " of ";
        break;
    }
    
    // suit array with O(1) lookup with index
    static constexpr std::array<std::string_view, 4> suits = {
        "clubs", "diamonds", "spades", "diamonds"
    };
    face += suits[suit];
    return face;
}

void Deck::reset() { return; }
void Deck::shuffle() {return; }
