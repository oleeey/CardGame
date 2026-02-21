//---------------------------------------------------------------------------------------------------------------------
//
// Card Game - HelpConfig.hpp
//
// Defines the HelpConfig class, which loads and stores help text from a configuration file.
// Provides a method to print the help content line by line.
//
// Group: Herbsthofer Julia
//
// Author: Leon, Johannes, Oliver
//---------------------------------------------------------------------------------------------------------------------
//
#include "ConfigParser.hpp"
#include <vector>
#include <string>

#ifndef HELP_CONFIG_HPP
#define HELP_CONFIG_HPP

class HelpConfig
{
  std::vector<std::string> command_list_;

public:
  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Constructs a new HelpConfig object by loading configuration from the specified file path.
  ///
  /// @param config_path The path to the help config file.
  //
  HelpConfig(const std::string &config_path);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Deleted copy constructor to prevent copying of HelpConfig objects..
  //
  HelpConfig(const HelpConfig &) = delete;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Default destructor as we do not need to free dynamic memory.
  //
  ~HelpConfig() = default;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Prints the help config (for help command)
  //
  void printHelp();
};

#endif
