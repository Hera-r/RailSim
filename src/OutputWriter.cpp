#include "OutputWriter.hpp"
#include "Train.hpp"

#include <iomanip>
#include <iostream>
#include <sstream>

std::string OutputWriter::buildFilename(const std::string &trainName,
                                        const std::string &departureTime) {
  return trainName + "_" + departureTime + ".result";
}

std::string OutputWriter::formatTime(int totalMinutes) {
  int h = totalMinutes / 60;
  int m = totalMinutes % 60;
  std::ostringstream oss;
  oss << std::setfill('0') << std::setw(2) << h << "h" << std::setfill('0')
      << std::setw(2) << m;
  return oss.str();
}

std::string
OutputWriter::buildRailGraph(int segmentKm, int posKm,
                             const std::vector<int> &blockingPositions) {
  std::string graph;
  for (int i = 0; i < segmentKm; ++i) {
    bool isBlocked = false;
    for (size_t j = 0; j < blockingPositions.size(); ++j) {
      if (blockingPositions[j] == i) {
        isBlocked = true;
        break;
      }
    }
    if (i == posKm)
      graph += "[x]";
    else if (isBlocked)
      graph += "[O]";
    else
      graph += "[ ]";
  }
  return graph;
}

bool OutputWriter::writeResultFile(const std::string &filename,
                                   const std::string &trainName,
                                   const std::string &travelTime,
                                   const std::vector<SimLogEntry> &logs) {
  std::ofstream file(filename);
  if (!file.is_open()) {
    std::cout << "Error: failed to create output file " << filename
              << std::endl;
    return false;
  }

  file << "Train : " << trainName << std::endl;
  file << "Final travel time : " << travelTime << std::endl;
  file << std::endl;

  for (size_t i = 0; i < logs.size(); ++i) {
    const SimLogEntry &e = logs[i];
    std::string timeStr = formatTime(e.elapsedMinutes);

    std::ostringstream fromPad, toPad;
    fromPad << std::setw(10) << std::right << e.fromNode;
    toPad << std::setw(10) << std::right << e.toNode;

    std::ostringstream distStr;
    distStr << std::fixed << std::setprecision(2) << e.distanceLeft << "km";

    std::ostringstream stateStr;
    stateStr << std::setw(8) << std::right << e.stateName;

    std::string railGraph = buildRailGraph(
        e.segmentLengthKm, e.positionInSegment, e.blockingPositions);

    file << "[" << timeStr << "] - "
         << "[" << fromPad.str() << "]"
         << "[" << toPad.str() << "] - "
         << "[" << distStr.str() << "] - "
         << "[" << stateStr.str() << "] - " << railGraph << std::endl;
  }

  file.close();
  std::cout << "Output written to " << filename << std::endl;
  return true;
}
