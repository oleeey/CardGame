//---------------------------------------------------------------------------------------------------------------------
//
// Card Game - RedrawCommand.hpp
//
// Defines the RedrawCommand class, which allows the player to redraw their hand.
// Moves all hand cards back to the deck, draws new cards (one less), and updates redraw count.
//
// Group: Herbsthofer Julia
//
// Author: Leon, Johannes, Oliver
//---------------------------------------------------------------------------------------------------------------------
//
#ifndef REDRAW_COMMAND_HPP
#define REDRAW_COMMAND_HPP

#include "Command.hpp"
class Game;

class RedrawCommand : public Command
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
  explicit RedrawCommand(Game *game) : game_{game} {};

  //---------------------------------------------------------------------------------------------------------------------
  /// Executes the redraw command
  ///
  /// @param &arguments const reference to a vector of strings containing the command arguments
  //
  void execute(const std::vector<std::string> &arguments) override;
};

#endif
