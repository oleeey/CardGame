//---------------------------------------------------------------------------------------------------------------------
//
// Card Game - Player.hpp
//
// Defines the Player class, which manages a player's state including health, mana, deck, hand, and graveyard.
// Provides methods to modify health and mana, draw cards, and retrieve the player ID.
//
// Group: Herbsthofer Julia
//
// Author: Leon, Johannes, Oliver
//---------------------------------------------------------------------------------------------------------------------
//
#ifndef PLAYER_HPP
#define PLAYER_HPP

#include "Deck.hpp"
#include "PlayerId.hpp"

enum Role
{
  ATTACKER,
  DEFENDER,
};

class Player
{
private:
  int id_, health_;
  int current_health_;
  int mana_size_;
  int current_mana_;
  int num_redraw_;
  std::string name_;
  Role role_;
  Deck deck_, hand_, graveyard_;
  bool can_redraw_;

public:
  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Constructs a new Player object with the specified ID and initializes role accordingly.
  ///
  /// @param id The player's unique identifier.
  //
  Player(int id)
      : id_(id), num_redraw_(0), deck_(), hand_(), graveyard_(), can_redraw_(true)
  {
    switch (id)
    {
    case 1:
      role_ = ATTACKER;
      break;
    case 2:
      role_ = DEFENDER;
      break;
    default:
      break;
    }
  };

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Default destructor as we do not need to free dynamic memory.
  //
  ~Player() = default;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Sets the player's health to the specified value.
  ///
  /// @param health The new health value.
  //
  void setHealth(int health)
  {
    health_ = health;
  };

  //---------------------------------------------------------------------------------------------------------------------
  ///
  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Sets the player's current health to the specified value.
  ///
  /// @param health The new health value.
  //
  //
  void setCurrentHealth(int curr_health)
  {
    current_health_ = curr_health;
  }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  ///
  /// Sets the player's mana size to the specified value.
  ///
  /// @param mana The new mana size.
  //
  void setManaSize(int mana)
  {
    mana_size_ = mana;
  };

  //---------------------------------------------------------------------------------------------------------------------
  ///
  ///
  /// Sets the player's current mana to the specified value.
  ///
  /// @param mana The new mana.
  //
  void setCurrentMana(int mana)
  {
    current_mana_ = mana;
  };

  //---------------------------------------------------------------------------------------------------------------------
  ///
  ///
  /// Increase the player's mana size by 1.
  //
  void increaseManaSize() { mana_size_++; }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  ///
  /// Refills the player's mana to the his mana size.
  //
  void refillMana() { current_mana_ = mana_size_; }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Return player's id
  ///
  /// @return players id.
  //
  int getID() { return id_; }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Return player's id
  ///
  /// @return players id.
  //
  int getID() const { return id_; }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Return player's base health
  ///
  /// @return player's base health.
  //
  int getHealth() const { return health_; }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Return player's current health
  ///
  /// @return player's current health.
  //
  int getCurrentHealth() const { return current_health_; }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Return player's current mana
  ///
  /// @return player's current mana.
  //
  int getCurrentMana() const { return current_mana_; }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Return mana pool size
  ///
  /// @return mana pool size
  //
  int manaPoolSize() const { return mana_size_; }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Returns the number of redraws the player has performed.
  ///
  /// @return The count of redraws.
  //
  int getNumRedraw() const { return num_redraw_; }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Returns whether the player is allowed to redraw.
  ///
  /// @return True if the player can redraw, false otherwise.
  //
  bool getCanRedraw() const { return can_redraw_; }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Disables the player's ability to redraw.
  //
  void disableCanRedraw() { can_redraw_ = false; }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Increments the player's redraw count by one.
  //
  void increaseNumRedraw() { num_redraw_++; }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  ///
  /// Draws the top card from the deck and adds it to the player's hand.
  ///
  /// @return True if a card was drawn, false if the deck was empty.
  //
  bool drawCard();

  //---------------------------------------------------------------------------------------------------------------------
  ///
  ///
  /// Returns the player's role.
  ///
  /// @return The player's role.
  //
  Role getRole() { return role_; }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  ///
  /// Returns a reference to the player's hand (deck of cards in hand).
  ///
  /// @return A reference to the hand deck.
  //
  Deck &getHand() { return hand_; }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  ///
  /// Returns a reference to the player's hand (deck of cards in hand).
  ///
  /// @return A reference to the hand deck.
  //
  const Deck &getHand() const { return hand_; }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  ///
  /// Returns a reference to the player's deck.
  ///
  /// @return A reference to the player's deck.
  //
  Deck &getDeck() { return deck_; }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  ///
  /// Returns a reference to the player's deck.
  ///
  /// @return A reference to the player's deck.
  //
  const Deck &getDeck() const { return deck_; }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  ///
  /// Returns a reference to the player's graveyard (discard pile).
  ///
  /// @return A reference to the graveyard deck.
  //
  Deck &getGraveyard() { return graveyard_; }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  ///
  /// Returns a reference to the player's graveyard (discard pile).
  ///
  /// @return A reference to the graveyard deck.
  //
  const Deck &getGraveyard() const { return graveyard_; }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  ///
  /// Returns the PlayerId enum corresponding to the player's ID.
  ///
  /// @return PlayerId::One if id_ is 1, otherwise PlayerId::Two.
  //
  PlayerId getPlayerId();
};

#endif // PLAYER_HPP
