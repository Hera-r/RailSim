#ifndef FILEPARSER_HPP
#define FILEPARSER_HPP

#include "IParser.hpp"
#include <string>
#include <vector>

class Train;
class Simulation;

class NetworkParser : public IConfigParser {
public:
  bool parse(const std::string &filePath);
  const std::vector<std::string> &getCityNames() const { return cityNames_; }

private:
  std::vector<std::string> cityNames_;
};

class TrainParser : public IConfigParser {
public:
  TrainParser();
  ~TrainParser();

  bool parse(const std::string &filePath);
  void setCityNames(const std::vector<std::string> &names) {
    cityNames_ = names;
  }
  std::vector<Train *> &getTrains() { return trains_; }

private:
  std::vector<std::string> cityNames_;
  std::vector<Train *> trains_;
};

#endif
