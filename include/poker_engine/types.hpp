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

    // constructor
    Card(int a);
    auto getValue() const -> std::string;
};

// Decks will always contain 52 cards(change if needed later)
struct Deck {
    std::size_t deckSize;

    Card deck[52];

    void reset();
    void shuffle();
};
