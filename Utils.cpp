#include "Utils.hpp"
#include "algorithm"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <string>

std::vector<std::string> Utils::separateString(std::string input, char delimiter)
{
  std::stringstream stream(input);
  std::string val;
  std::vector<std::string> output;

  while (std::getline(stream, val, delimiter))
  {
    output.push_back(val);
  }
  return output;
}

// From A1
std::string Utils::stringToLower(const std::string &str)
{
  std::string result = str;
  std::transform(result.begin(), result.end(), result.begin(), ::tolower);
  return result;
}

std::string Utils::stringToUpper(const std::string &str)
{
  std::string result = str;
  std::transform(result.begin(), result.end(), result.begin(), ::toupper);
  return result;
}

// From A1
std::vector<std::string> Utils::splitLine(const std::string &s, const std::string &delimiter)
{
  std::vector<std::string> tokens;
  std::string temp = s;
  size_t pos = 0;
  std::string token;

  while ((pos = temp.find(delimiter)) != std::string::npos)
  {
    token = temp.substr(0, pos);
    tokens.push_back(token);
    temp.erase(0, pos + delimiter.length());
  }

  tokens.push_back(temp);
  return tokens;
}

std::vector<std::string> Utils::getConfig(const std::string config_path)
{
  std::ifstream config_file(config_path);
  std::vector<std::string> config;
  std::string line;

  if (config_file.is_open())
  {
    while (getline(config_file, line))
    {
      config.push_back(line);
    }
  }
  return config;
}

std::string Utils::trim(const std::string &s)
{
  const auto first = s.find_first_not_of(" \t\r\n");
  if (first == std::string::npos)
    return {};
  const auto last = s.find_last_not_of(" \t\r\n");
  return s.substr(first, last - first + 1);
}

// From: chatgpt
// begin
std::string Utils::intToTwoDigitString(int number)
{
  std::string str;
  if (number <= 99)
  {
    std::ostringstream oss;
    oss << std::setw(2) << std::setfill('0') << number;
    str = oss.str();
  }
  else
  {
    str = "**";
  }

  return str;
}
// end
