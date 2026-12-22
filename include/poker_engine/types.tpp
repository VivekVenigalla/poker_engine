#include <random>
#include <algorithm>

// ----------- DECK METHODS WITH TEMPLATE -------------

template <strictly_derived_from<Card> DerivedCardClass>
Deck<DerivedCardClass>::Deck(const unsigned int& deckSize) : m_deckSize(deckSize) {
    if (deckSize > 64) {
        throw std::out_of_range("Deck Size cannot be larger than 64");
    } // if error handling for out of range

    // if deck size is valid reset the deck
    this->reset();
}

template <strictly_derived_from<Card> DerivedCardClass>
void Deck<DerivedCardClass>::reset() {
    this->m_deck.clear(); // clear all elements
    this->m_deck.reserve(this->m_deckSize); // reserve m_deckSize Card elemens worth of space

    // emplace elements back
    for (std::size_t i = 0; i < this->m_deckSize; i++) {
        this->m_deck.emplace_back(i);
    } // for

}

template <strictly_derived_from<Card> DerivedCardClass>
void Deck<DerivedCardClass>::shuffle() {
    std::random_device rd; // create random seed generator
    // rd() generates the random seed
    // mt19337 uses the seed to generate a random number
    std::mt19937 gen(rd());

    // shuffle the deck
    std::shuffle(this->m_deck.begin(), this->m_deck.end(), gen);
}

template <strictly_derived_from<Card> DerivedCardClass>
void Deck<DerivedCardClass>::shuffle(std::mt19937& generator) {
    std::shuffle(this->m_deck.begin(), this->m_deck.end(), generator);
}