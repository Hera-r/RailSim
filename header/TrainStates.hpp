#ifndef TRAINSTATES_HPP
#define TRAINSTATES_HPP

#include "ITrainState.hpp"

class SpeedUpState : public ITrainState {
public:
  void update(Train &train, double dt);
  std::string getName() const { return "Speed up"; }
};

class MaintainState : public ITrainState {
public:
  void update(Train &train, double dt);
  std::string getName() const { return "Maintain"; }
};

class BrakingState : public ITrainState {
public:
  void update(Train &train, double dt);
  std::string getName() const { return "Braking"; }
};

class StoppedState : public ITrainState {
public:
  void update(Train &train, double dt);
  std::string getName() const { return "Stopped"; }
};

#endif
