#include "FileParser.hpp"
#include "GraphFactory.hpp"
#include "NodeList.hpp"
#include "Train.hpp"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>

bool NetworkParser::parse(const std::string &filePath) {
  std::string line;
  std::ifstream myfile(filePath);
  std::string word;

  if (!myfile.is_open()) {
    std::cout << "Error: failed to open " << filePath << '\n';
    return false;
  } else {
    int numLine = 0;
    while (getline(myfile, line)) {
      numLine++;
      if (line.empty())
        continue;

      std::istringstream iss(line);
      if (!(iss >> word))
        return false;
      if (word == "Node") {
        std::string city, extra;

        if (!(iss >> city)) {
          std::cout << "Error on line " << numLine << ": invalid city format\n";
          return false;
        }
        if ((iss >> extra)) {
          std::cout << "Error on line " << numLine
                    << ": unexpected extra element \"" << extra << "\"\n";
          return false;
        }
        if (std::find(cityNames_.begin(), cityNames_.end(), city) !=
            cityNames_.end()) {
          std::cout << "Error on line " << numLine << ": duplicate city name\n";
          return false;
        }
        cityNames_.push_back(city);
        NodeList::getInstance().addNode(GraphFactory::createNode(city));
      } else if (word == "Rail") {
        std::string linkA, linkB, extra;
        double lengthKm, speedLimit;

        if (!(iss >> linkA >> linkB >> lengthKm >> speedLimit)) {
          std::cout << "Error on line " << numLine << ": invalid rail format\n";
          return false;
        }
        if ((iss >> extra)) {
          std::cout << "Error on line " << numLine
                    << ": unexpected extra element \"" << extra << "\"\n";
          return false;
        }

        Node *nodeA = NodeList::getInstance().findNodeName(linkA);
        Node *nodeB = NodeList::getInstance().findNodeName(linkB);
        if (!nodeA) {
          std::cout << "Error on line " << numLine << ": unknown node \""
                    << linkA << "\"\n";
          return false;
        }
        if (!nodeB) {
          std::cout << "Error on line " << numLine << ": unknown node \""
                    << linkB << "\"\n";
          return false;
        }
        nodeA->addEge(GraphFactory::createEdge(nodeB, lengthKm, speedLimit));
        nodeB->addEge(GraphFactory::createEdge(nodeA, lengthKm, speedLimit));
      } else {
        std::cout << "Error on line " << numLine << ": unknown keyword \""
                  << word << "\"\n";
        return false;
      }
    }
  }
  return true;
}

static bool isTrainIdValid(const std::string &s) {
  if (s.length() != 7)
    return false;
  if (s.compare(0, 5, "Train") != 0)
    return false;

  char last1 = s[5];
  char last2 = s[6];

  if (!std::isupper(last1) || !std::isupper(last2))
    return false;
  if (last1 == last2)
    return false;

  return true;
}

static bool isHourFormatValid(const std::string &s) {
  std::istringstream iss(s);
  int h;
  char sep;
  int min;

  if (!(iss >> h >> sep >> min))
    return false;
  if (h < 0 || h > 23)
    return false;
  if (min < 0 || min > 59)
    return false;
  if (sep != 'h')
    return false;

  return true;
}

static int parseHourToMinutes(const std::string &s) {
  std::istringstream iss(s);
  int h;
  char sep;
  int min;
  iss >> h >> sep >> min;
  return h * 60 + min;
}

TrainParser::TrainParser() {}

bool TrainParser::parse(const std::string &filePath) {
  std::string line;
  std::ifstream myfile(filePath);

  if (!myfile.is_open()) {
    std::cout << "Error: failed to open " << filePath << '\n';
    return false;
  } else {
    int numLine = 0;
    while (getline(myfile, line)) {
      numLine++;
      if (line.empty())
        continue;

      std::istringstream iss(line);
      std::string name;
      if (!(iss >> name)) {
        std::cout << "Error on line " << numLine
                  << ": failed to read train name\n";
        return false;
      }

      int weight;
      float coef, max_acceleration, max_brake_force;
      std::string dep_station, arrival_station, hour_dep, duration;

      if (!(iss >> weight >> coef >> max_acceleration >> max_brake_force >>
            dep_station >> arrival_station >> hour_dep >> duration)) {
        std::cout << "Error on line " << numLine << ": invalid train format\n";
        return false;
      }

      std::string extra;
      if (iss >> extra) {
        std::cout << "Error on line " << numLine
                  << ": unexpected extra element\n";
        return false;
      }
      if (!isTrainIdValid(name)) {
        std::cout << "Error on line " << numLine << ": invalid ID '" << name
                  << "'. Must be exactly 7 chars, start with 'Train', end with "
                     "two different uppercase letters (e.g., 'TrainAB').\n";
        return false;
      }
      if (std::find(cityNames_.begin(), cityNames_.end(), dep_station) ==
          cityNames_.end()) {
        std::cout << "Error on line " << numLine << ": unknown city name \""
                  << dep_station << "\"\n";
        return false;
      }
      if (std::find(cityNames_.begin(), cityNames_.end(), arrival_station) ==
          cityNames_.end()) {
        std::cout << "Error on line " << numLine << ": unknown city name \""
                  << arrival_station << "\"\n";
        return false;
      }
      if (!isHourFormatValid(hour_dep) || !isHourFormatValid(duration)) {
        std::cout << "Error on line " << numLine
                  << ": invalid hour or duration format. Format must be HHhMM "
                     "(e.g., 14h00).\n";
        return false;
      }

      Node *depNode = NodeList::getInstance().findNodeName(dep_station);
      Node *arrNode = NodeList::getInstance().findNodeName(arrival_station);
      int depMinutes = parseHourToMinutes(hour_dep);
      int stopMinutes = parseHourToMinutes(duration);

      Train *train = GraphFactory::createTrain(
          name, weight, coef, max_acceleration, max_brake_force, depNode,
          arrNode, depMinutes, stopMinutes);
      trains_.push_back(train);
    }
  }
  return true;
}

TrainParser::~TrainParser() {}
