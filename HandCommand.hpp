//---------------------------------------------------------------------------------------------------------------------
//
// Card Game - HandCommand.hpp
//
// Defines the HandCommand class, which displays the current player's hand.
// Prints all cards in ASCII format, organized in rows, or shows a border message if empty.
//
// Group: Herbsthofer Julia
//
// Author: Leon, Johannes, Oliver
//---------------------------------------------------------------------------------------------------------------------
//
#ifndef HAND_COMMAND_HPP
#define HAND_COMMAND_HPP

#include "Command.hpp"

#include <vector>
#include <string>

class Game;

class HandCommand : public Command
{
  Game &game_;

public:
  //---------------------------------------------------------------------------------------------------------------------
  /// Constructor
  /// Explicit to prevent implicit conversions.
  ///
  /// @param Game* game Pointer to the game object
  //
  explicit HandCommand(Game &game);

  //---------------------------------------------------------------------------------------------------------------------
  /// Executes the hand command
  ///
  /// @param &arguments const reference to a vector of strings containing the command arguments
  //
  void execute(const std::vector<std::string> &arguments) override;
};

#endif
