//---------------------------------------------------------------------------------------------------------------------
//
// Card Game - Command.hpp
//
// Defines the abstract command class, which is the base class for all commands
//
// Group: Herbsthofer Julia
//
// Author: Leon, Johannes, Oliver
//---------------------------------------------------------------------------------------------------------------------
//
#include <vector>
#include <string>
#include <iostream>

#ifndef COMMAND_HPP
#define COMMAND_HPP

class Command
{
  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Constructs a Command object. Protected because Command is an abstract base class.
  /// Intended to be called only by derived classes.
  /// This is a pure virtual class, cannot be instantiated directly.
  //
protected:
  Command() = default;

public:
  virtual ~Command() = default;
  virtual void execute(const std::vector<std::string> &arguments) = 0;
};

#endif
