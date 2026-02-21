//---------------------------------------------------------------------------------------------------------------------
//
// Card Game - HelpCommand.hpp
//
// Defines the HelpCommand class, which displays help information.
// Calls the help configuration to print available commands and usage.
//
// Group: Herbsthofer Julia
//
// Author: Leon, Johannes, Oliver
//---------------------------------------------------------------------------------------------------------------------
//
#ifndef HELP_COMMAND_HPP
#define HELP_COMMAND_HPP

#include "Command.hpp"
#include "HelpConfig.hpp"

class Game;

class HelpCommand : public Command
{
  HelpConfig &help_config_;
  Game *game_;

public:
  //---------------------------------------------------------------------------------------------------------------------
  /// Constructor
  /// Explicit to prevent implicit conversions.
  ///
  /// @param Game* game Pointer to the game object
  //
  HelpCommand(HelpConfig &help_config, Game *game) : help_config_{help_config}, game_{game} {}

  //---------------------------------------------------------------------------------------------------------------------
  /// Executes the help command
  ///
  /// @param &arguments const reference to a vector of strings containing the command arguments
  //
  void execute(const std::vector<std::string> &) override;
};

#endif
