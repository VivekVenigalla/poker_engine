#include "../include/poker_engine/types.hpp"
#include <array>
#include <bit>
#include <iostream>
#include <stdexcept>

// ----------- CARD METHODS -------------

Card::Card(const unsigned int& bit_position) {

    if (bit_position > 63) {
        throw std::out_of_range("Invalid bit position. Must be between 0 and 63");
    } // if

    this->m_bitmask = 0;
    // switch on the bit_position bit
    this->m_bitmask |= (1ULL << bit_position);
}

auto Card::toString() const -> std::string {
    std::string face;

    // get the index of teh switched on bit
    const std::uint8_t idx = static_cast<std::uint8_t>(std::countr_zero(this->m_bitmask));
    if (idx > 63) {
        throw std::out_of_range("Invalid bit position switched on. Please check constructor");
    }

    const std::uint8_t rank = (idx) % 13;
    const std::uint8_t suit = idx / 13;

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

// ----------- DECK METHODS -------------

Deck::Deck(const unsigned int& deckSize) : m_deckSize(deckSize) {
    if (deckSize > 64) {
        throw std::out_of_range("Deck Size cannot be larger than 64");
    } // if error handling for out of range

    // if deck size is valid reset the deck
    this->reset();
}


void Deck::reset() {
    this->m_deck.clear(); // clear all elements
    this->m_deck.reserve(this->m_deckSize); // reserve m_deckSize Card elemens worth of space

    // emplace elements back
    for (std::size_t i = 0; i < this->m_deckSize; i++) {
        this->m_deck.emplace_back(i);
    } // for

}
void Deck::shuffle() {return; }
