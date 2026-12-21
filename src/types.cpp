#include "../include/poker_engine/types.hpp"
#include <unordered_map>
#include <bit>

auto Card::getValue() const -> std::string {
    std::string face;
    std::uint8_t idx = static_cast<uint8_t>(std::countr_zero(this->bitmask));
    std::uint8_t rank = idx % 13;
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
        face += rank;
        face += " of ";
        break;
    }
    
    // suit hashmap lookup
    std::unordered_map<std::uint8_t, std::string> suits = {
        {0, "clubs"}, {1, "diamonds"}, {2, "spades"}, {3, "diamonds"}};
    // we know that every 13 indices is a suit, so first detect where the 0 is
    face += suits[idx / 13];
    return face;
}

void Deck::reset() { return; }
void Deck::shuffle() {return; }
