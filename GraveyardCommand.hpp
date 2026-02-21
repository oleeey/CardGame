//---------------------------------------------------------------------------------------------------------------------
//
// Card Game - GraveyardCommand.hpp
//
// Defines the GraveyardCommand class, which displays the current player's graveyard.
// Lists all cards in the graveyard or shows a border message if empty.
//
// Group: Herbsthofer Julia
//
// Author: Leon, Johannes, Oliver
//---------------------------------------------------------------------------------------------------------------------
//
#ifndef GRAVEYARD_COMMAND_HPP
#define GRAVEYARD_COMMAND_HPP

#include "Command.hpp"
class Game;

class GraveyardCommand : public Command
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
  explicit GraveyardCommand(Game *game) : game_{game} {};

  //---------------------------------------------------------------------------------------------------------------------
  /// Executes the graveyard command
  ///
  /// @param &arguments const reference to a vector of strings containing the command arguments
  //
  void execute(const std::vector<std::string> &arguments) override;
};

#endif
