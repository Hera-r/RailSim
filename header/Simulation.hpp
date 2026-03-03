#ifndef SIMULATION_HPP
#define SIMULATION_HPP

#include "OutputWriter.hpp"
#include <string>
#include <vector>

class Train;
class EventGenerator;

class Simulation {
public:
  Simulation();
  ~Simulation();

  void addTrain(Train *train);
  void run();

private:
  void updateTrain(Train *train, double dt);
  bool isRailBlocked(Train *train, int edgeIndex) const;

  std::vector<Train *> trains_;
  EventGenerator *eventGenerator_;
  static const double TIME_STEP;
};

#endif
