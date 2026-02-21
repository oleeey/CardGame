//---------------------------------------------------------------------------------------------------------------------
//
// Card Game - Utils.hpp
//
// Defines the Utils class, which provides helper functions
//
// Group: Herbsthofer Julia
//
// Author: Leon, Johannes, Oliver
//---------------------------------------------------------------------------------------------------------------------
//
#ifndef UTILS_HPP
#define UTILS_HPP

#include <iostream>
#include <sstream>
#include <vector>

class Utils
{
public:
  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Deleted default constructor to prevent instantiation of Utils class.
  //
  Utils() = delete;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Deleted copy constructor to prevent copying of Utils class objects.
  //
  Utils(const Utils &) = delete;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Deleted destructor because no constructor
  //
  ~Utils() = delete;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Splits the input string into a vector of substrings separated by the specified delimiter.
  ///
  /// @param input The string to separate.
  /// @param delimiter The character used as the delimiter.
  ///
  /// @return A vector of substrings obtained by splitting the input string
  //
  static std::vector<std::string> separateString(std::string input, char delimiter);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Converts the input string to lowercase.
  ///
  /// @param str The string to convert.
  ///
  /// @return The lowercase version of the input string.
  //
  static std::string stringToLower(const std::string &str);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Converts the input string to uppercase.
  ///
  /// @param str The string to convert.
  ///
  /// @return The uppercase version of the input string.
  //
  static std::string stringToUpper(const std::string &str);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Splits the input string into a vector of substrings separated by the specified delimiter string.
  ///
  /// @param s The string to split.
  /// @param delimiter The substring used as the delimiter.
  ///
  /// @return A vector of substrings obtained by splitting the input string.
  //
  static std::vector<std::string> splitLine(const std::string &s, const std::string &delimiter);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Reads a configuration file and returns its lines as a vector of strings.
  ///
  /// @param config_path The path to the configuration file.
  ///
  /// @return A vector containing each line of the configuration file.
  //
  static std::vector<std::string> getConfig(const std::string config_path);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Removes leading and trailing whitespace from the input string.
  ///
  /// @param s The string to trim.
  ///
  /// @return The trimmed string without leading or trailing whitespace.
  //
  static std::string trim(const std::string &s);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Converts an integer to a two-digit string, padding with zeros if necessary.
  /// Returns "**" if the number is greater than 99.
  ///
  /// @param number The integer to convert.
  ///
  /// @return A two-digit string representation of the number or "**" if out of range.
  //
  static std::string intToTwoDigitString(int number);
};

#endif // UTILS_HPP
