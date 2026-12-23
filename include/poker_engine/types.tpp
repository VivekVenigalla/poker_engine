#include <random>
#include <algorithm>
#include <vector>
#include <iterator>

namespace poker {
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

    // shuffle methods
    // resetting the deck allows for all seeds to be deterministic regardless of initial condition of deck
    template <strictly_derived_from<Card> DerivedCardClass>
    void Deck<DerivedCardClass>::shuffle() {
        this->reset();
        std::random_device rd; // create random seed generator
        // rd() generates the random seed
        // mt19337 uses the seed to generate a random number
        std::mt19937 gen(rd());

        // shuffle the deck
        std::shuffle(this->m_deck.begin(), this->m_deck.end(), gen);
    }

    template <strictly_derived_from<Card> DerivedCardClass>
    void Deck<DerivedCardClass>::shuffle(std::mt19937& generator) {
        this->reset();
        std::shuffle(this->m_deck.begin(), this->m_deck.end(), generator);
    }

    template <strictly_derived_from<Card> DerivedCardClass>
    auto Deck<DerivedCardClass>::deal(std::size_t& numCards) -> std::vector<DerivedCardClass> {
        // check if numCards is valud
        if (numCards > this->m_deck.size()) {
            throw std::out_of_range("Invalid numCards ; numCards is greater than deckSize");
        } // if

        // create vector and move elements
        std::vector<DerivedCardClass> returnVector(
            std::make_move_iterator(this->m_deck.begin()),
            std::make_move_iterator(this->m_deck.begin() + numCards)
        );

        // remove elements from m_deck
        this->m_deck.erase(this->m_deck.begin(), this->m_deck.begin() + numCards);

        return returnVector;
    }

} // poker