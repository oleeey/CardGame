//---------------------------------------------------------------------------------------------------------------------
//
// Card Game - MessageConfig.hpp
//
// Defines the MessageConfig class, which parses and stores message configuration data.
// Maps message keys to text and provides access to messages by key.
//
// Group: Herbsthofer Julia
//
// Author: Leon, Johannes, Oliver
//---------------------------------------------------------------------------------------------------------------------
//
#ifndef MESSAGE_CONFIG_HPP
#define MESSAGE_CONFIG_HPP

#include <map>
#include "Utils.hpp"

class MessageConfig
{
private:
  std::vector<std::string> config_;
  std::map<std::string, std::string> messages_;
  bool is_valid_ = true;

public:
  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Constructs a new MessageConfig object.
  //
  //
  MessageConfig() {};

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Default destructor as we do not need to free dynamic memory.
  //
  ~MessageConfig() = default;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Sets the message configuration from the provided configuration vector.
  ///
  /// @param new_config The configuration vector.
  //
  void setConfig(std::vector<std::string> new_config, const std::string &config_path);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Initializes the message configuration by parsing the loaded config data.
  //
  void initMsgConfig();

  //---------------------------------------------------------------------------------------------------------------------
  ///
  ///
  /// Returns the map of messages.
  ///
  /// @return A map containing message keys and their corresponding strings.
  //
  std::map<std::string, std::string> getMessages()
  {
    return messages_;
  };

  //---------------------------------------------------------------------------------------------------------------------
  ///
  //
  /// Returns the message string associated with the given key.
  ///
  /// @param key The message key.
  ///
  /// @return The corresponding message string.
  //
  std::string getMessage(std::string key)
  {
    return messages_[key];
  };

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Checks if message config is correct. (opens and also start with the magic number)
  ///
  /// @return if message config is correct
  //
  bool isValid() { return is_valid_; };
};

#endif // MESSAGECONFIG_HPP
