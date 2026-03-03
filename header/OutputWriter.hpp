#ifndef OUTPUTWRITER_HPP
#define OUTPUTWRITER_HPP

#include <fstream>
#include <string>
#include <vector>

class Train;

struct SimLogEntry {
  int elapsedMinutes;
  std::string fromNode;
  std::string toNode;
  double distanceLeft;
  std::string stateName;
  int segmentLengthKm;
  int positionInSegment;
  std::vector<int> blockingPositions;
};

class OutputWriter {
public:
  static std::string buildFilename(const std::string &trainName,
                                   const std::string &departureTime);
  static bool writeResultFile(const std::string &filename,
                              const std::string &trainName,
                              const std::string &travelTime,
                              const std::vector<SimLogEntry> &logs);
  static std::string formatTime(int totalMinutes);

private:
  static std::string buildRailGraph(int segmentKm, int posKm,
                                    const std::vector<int> &blockingPositions);
};

#endif
