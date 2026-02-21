//---------------------------------------------------------------------------------------------------------------------
//
// Card Game - TraitsConfig.hpp
//
// Defines the TraitsConfig class, which parses and stores trait descriptions from configuration data.
// Maps trait identifiers to their corresponding descriptions.
//
// Group: Herbsthofer Julia
//
// Author: Leon, Johannes, Oliver
//---------------------------------------------------------------------------------------------------------------------
//
#ifndef TRAITS_CONFIG_HPP
#define TRAITS_CONFIG_HPP

#include <map>
#include "Utils.hpp"

class TraitsConfig
{
private:
  std::vector<std::string> config_;
  std::map<std::string, std::string> traits_;

public:
  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Constructs a new TraitsConfig object.
  //
  TraitsConfig() {};

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Default destructor as we do not need to free dynamic memory.
  //
  ~TraitsConfig() = default;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Sets the traits configuration from the provided configuration vector.
  ///
  /// @param new_config The new configuration vector.
  //
  void setConfig(std::vector<std::string> new_config);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Initializes the traits configuration by parsing the loaded config data.
  //
  void initConfig();

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Returns the map of traits.
  ///
  /// @return A map containing trait keys and their corresponding descriptions.
  //
  std::map<std::string, std::string> getTraits() const { return traits_; }
};

#endif // TRAITSCONFIG_HPP
