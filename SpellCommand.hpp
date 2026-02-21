//---------------------------------------------------------------------------------------------------------------------
//
// Card Game - SpellCommand.hpp
//
// Defines the SpellCommand class, which handles casting spell cards.
// Processes general, target, and graveyard spells, applying effects to creatures, players, or the board based on the spell type.
//
// Group: Herbsthofer Julia
//
// Author: Leon, Johannes, Oliver
//---------------------------------------------------------------------------------------------------------------------
//
#ifndef SPELL_COMMAND_HPP
#define SPELL_COMMAND_HPP

#include "Command.hpp"
class Game;

class SpellCommand : public Command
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
  explicit SpellCommand(Game *game) : game_{game} {};

  //---------------------------------------------------------------------------------------------------------------------
  /// Executes the spell command
  ///
  /// @param &arguments const reference to a vector of strings containing the command arguments
  //
  void execute(const std::vector<std::string> &arguments) override;
};

#endif
