#pragma once

#include <string>
#include <cstdint>

// the deck operates using the std::uint_64t
// each card is represented as a uint_64t object
// since the object is 64 bits long, it can easily accomodate all 52 cards
// using this in mind, cards are interpreted as one on bit

struct Card {
  // there is only one bit that can be on at a time
  // index 0-12 : clubs
  // index 13-25 : diamonds
  // index 26-38 : spades
  // index 39-51 : hearts
    std::uint64_t bitmask;

    /**
     * @brief Create a Card object.
     * 
     * Uses bit operations to only switch on one switch given a bit_position
     * 
     * @param bit_position Reference to which bit_position to modify.
     * @returns Card reference
     * @throws std::out_of_bounds exception if bit_position is invalid.
     */
    Card(int bit_position);

    /**
     * @brief Get the string representation of the card.
     * 
     * Uses bit operations to determine the switched on bit
     * Since each bit represents one card, it uses that index to perform
     * division and modulus operations to determine suit and rank respectively.
     * 
     * @returns std::string object.
     * @throws std::out_of_bounds if idx is invalid(should not happen).
     */
    auto toString() const -> std::string;
};

// Decks will always contain 52 cards(change if needed later)
struct Deck {
    std::size_t deckSize;

    Card deck[52];

    void reset();
    void shuffle();
};
