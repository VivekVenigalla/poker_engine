#include "../include/poker_engine/types.hpp"
#include <array>
#include <bit>
#include <iostream>


Card::Card(const int& bit_position) {

    this->bitmask = 0;
    // switch on the bit_position bit
    this->bitmask |= (1ULL << bit_position);
}

auto Card::toString() const -> std::string {
    std::string face;

    // get the index of teh switched on bit
    const int idx = static_cast<int>(std::countr_zero(this->bitmask));
    const int rank = (idx) % 13;
    const int suit = idx / 13;

    // handle special cases(face cards) to determine rank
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

    // append the suit to teh value
    face += suits[suit];
    return face;
}

void Deck::reset() { return; }
void Deck::shuffle() {return; }
