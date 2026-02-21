//---------------------------------------------------------------------------------------------------------------------
//
// Card Game - ConfigParser.hpp
//
// Defines the ConfigParser class, which reads a configuration file line by line.
// Returns its contents as a vector of strings.

//
// Group: Herbsthofer Julia
//
// Author: Leon, Johannes, Oliver
//---------------------------------------------------------------------------------------------------------------------
//
#ifndef CONFIG_PARSER_HPP
#define CONFIG_PARSER_HPP

#include <fstream>
#include "GameConfig.hpp"
#include "MessageConfig.hpp"

class Game;

class ConfigParser
{

protected:
  std::string game_config_path_;
  std::string msg_config_path_;
  std::string cards_config_path_;
  std::string traits_config_path_;

public:
  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Constructs a ConfigParser object and initializes the configuration file paths.
  ///
  /// @param game_config_path Path to the game configuration file.
  /// @param msg_config_path Path to the message configuration file.
  /// @param cards_config_path Path to the cards configuration file.
  /// @param traits_config_path Path to the traits configuration file.
  //
  ConfigParser(std::string game_config_path, std::string msg_config_path, std::string cards_config_path, std::string traits_config_path)
      : game_config_path_(game_config_path), msg_config_path_(msg_config_path), cards_config_path_(cards_config_path),
        traits_config_path_(traits_config_path) {};

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Default destructor as we do not need to free dynamic memory.
  //
  ~ConfigParser() = default;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Reads a configuration file and returns its content as a vector of strings (per line).
  ///
  /// @param config_path The path to the configuration file to read.
  ///
  /// @return A vector containing all lines from the configuration file.
  //
  std::vector<std::string> getConfig(std::string config_path);
};

#endif // CONFIGPARSER_HPP
