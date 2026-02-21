//---------------------------------------------------------------------------------------------------------------------
//
// Card Game - Deck.hpp
//
// Defines the Deck class, which manages a collection of cards.
// Supports adding, removing, accessing, and drawing cards from the deck.
//
// Defines the Deck class, which manages a collection of cards.
// Supports adding, removing, accessing, and drawing cards from the deck.
//
// Group: Herbsthofer Julia
//
// Author: Leon, Johannes, Oliver
//---------------------------------------------------------------------------------------------------------------------
//
#include "Card.hpp"
#include "CreatureCard.hpp"
#include "SpellCard.hpp"

#ifndef DECK_HPP
#define DECK_HPP

class Deck
{
public:
  std::vector<std::shared_ptr<Card>> cards_;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Constructs a new Deck object.
  //
  Deck() {};

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Default destructor as we do not need to free dynamic memory.
  //
  ~Deck() = default;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Adds a new card to the deck.
  ///
  /// @param new_card The card to add.
  //
  void addCard(std::shared_ptr<Card> new_card);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Returns a reference to the vector containing all cards in the deck.
  ///
  /// @return A reference to the vector of cards.
  //
  std::vector<std::shared_ptr<Card>> &getCards() { return cards_; }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Returns the number of cards in the deck.
  ///
  /// @return The number of cards.
  //
  std::size_t size() const { return cards_.size(); }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Removes and returns the top card from the deck.
  ///
  /// @return A shared pointer to the top card, or nullptr if the deck is empty.
  //
  std::shared_ptr<Card> popTop();

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Returns the card at the specified index.
  ///
  /// @param idx The index of the card.
  /// @return A shared pointer to the card at the given index, or nullptr if the index is out of range.
  //
  std::shared_ptr<Card> at(std::size_t idx) const;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Removes and returns the card at the specified index.
  ///
  /// @param idx The index of the card to remove.
  /// @return A shared pointer to the removed card, or nullptr if the index is out of range.
  //
  std::shared_ptr<Card> popAt(std::size_t idx);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Removes the specified card from the deck if it exists.
  ///
  /// @param card The card to remove.
  /// @return True if the card was removed, false otherwise.
  //
  bool removeCard(const std::shared_ptr<Card> &card);
};

#endif // DECK_HPP
