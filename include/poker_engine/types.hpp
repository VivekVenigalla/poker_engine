#pragma once

#include <string>
#include <cstdint>
#include <vector>
#include <concepts>
#include <type_traits>

// the deck operates using the std::uint_64t
// each card is represented as a uint_64t object
// since the object is 64 bits long, it can easily accomodate all 52 cards
// using this in mind, cards are interpreted as one on bit

// This is a base class for implementing classes to expand more into the actual types of cards
// Allows for custom poker games with different rule sets and custom cards
struct Card {
  // there is only one bit that can be on at a time
    std::uint64_t m_bitmask;

    /**
     * @brief Create a Card object.
     * 
     * Uses bit operations to only switch on one switch given a bit_position
     * 
     * @param bit_position Reference to which bit_position to modify.
     * @returns Card reference
     * @throws std::out_of_bounds exception if bit_position is invalid.
     */
    Card(const unsigned int& bit_position);

    // Card destructor since there exists a pure virtual function(toString)
    // This allows any deriving classes to inherit the destructor, which allows pointer deletions
    virtual ~Card() = default;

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
    virtual auto toString() const -> std::string = 0;
};

// Default card used in poker games
// index 0-12 : clubs
// index 13-25 : diamonds
// index 26-38 : spades
// index 39-51 : hearts
struct FrenchSuitedCard : Card {
    using Card::Card; // grab all constructors from Card

    auto toString() const -> std::string override;    
};

// Decks will always contain 52 cards(change if needed later)
// Decks use generics to ensure that the passed in cards are of Card 

// below is a template concept that ensures that the derived class is strictly derived from the baseclass
template <typename DerivedClass, typename BaseClass>
concept strictly_derived_from = // ensure DerivedCardClass derived Card and is not Card itself
    std::derived_from<DerivedClass, BaseClass> &&
    !std::is_same_v<std::remove_cv_t<DerivedClass>, std::remove_cv_t<BaseClass>>;


// below ensure that the generic derives card but is not card itself
template <strictly_derived_from<Card> DerivedCardClass>
struct Deck {
    std::size_t m_deckSize;
    std::vector<DerivedCardClass> m_deck;

    // Deck constructor(no documentation required) which calls reset
    Deck(const unsigned int& deckSize);

    void reset();

    void shuffle();
};

// include the .tpp file with the template implementing methods

#include "./types.tpp"
