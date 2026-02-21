//---------------------------------------------------------------------------------------------------------------------
//
// Card Game
//
// Defines the CreatureCommand class, which handles playing creature cards from hand.
// Validates input, checks rules (mana, field slot, card type), and places the creature on  board.
//
// Group: Herbsthofer Julia
//
// Author: Leon, Johannes, Oliver
//---------------------------------------------------------------------------------------------------------------------
//
#ifndef CREATURE_COMMAND_HPP
#define CREATURE_COMMAND_HPP

#include "Command.hpp"
class Game;

class CreatureCommand : public Command
{
private:
  Game *game_;

public:
  //---------------------------------------------------------------------------------------------------------------------
  /// Constructor
  /// Explicit to prevent implicit conversions.
  ///
  /// @param Game* game Pointer to the game object
  //
  explicit CreatureCommand(Game *game) : game_{game} {};

  //---------------------------------------------------------------------------------------------------------------------
  /// Executes the creature command
  ///
  /// @param &arguments const reference to a vector of strings containing the command arguments
  //
  void execute(const std::vector<std::string> &arguments) override;
};

#endif
