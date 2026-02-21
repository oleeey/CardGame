#include "ConfigParser.hpp"
#include "Game.hpp"

std::vector<std::string> ConfigParser::getConfig(std::string config_path)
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
