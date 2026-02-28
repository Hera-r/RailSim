#include "Train.hpp"
#include "Edge.hpp"
#include "ITrainState.hpp"

#include <iomanip>
#include <sstream>

Train::Train(const std::string &name, double weight, double frictionCoefficient,
             double maxAccelerationForce, double maxBrakeForce,
             Node *departureStation, Node *arrivalStation, int departureHour,
             int stopDurationMinutes)
    : name_(name), weight_(weight), frictionCoefficient_(frictionCoefficient),
      maxAccelerationForce_(maxAccelerationForce),
      maxBrakeForce_(maxBrakeForce), departureStation_(departureStation),
      arrivalStation_(arrivalStation), departureHour_(departureHour),
      stopDurationMinutes_(stopDurationMinutes), currentEdgeIndex_(0),
      currentSpeed_(0.0), positionOnEdge_(0.0), totalDistanceTraveled_(0.0),
      arrived_(false), started_(false), stopTimer_(0), elapsedMinutes_(0),
      state_(0) {}

Train::~Train() {}

Edge *Train::getCurrentEdge() const {
  if (currentEdgeIndex_ >= 0 && currentEdgeIndex_ < (int)path_.size())
    return path_[currentEdgeIndex_];
  return 0;
}

double Train::getTotalDistanceRemaining() const {
  double remaining = 0.0;
  if (currentEdgeIndex_ < (int)path_.size()) {
    remaining += path_[currentEdgeIndex_]->getLenghtKM() - positionOnEdge_;
    for (int i = currentEdgeIndex_ + 1; i < (int)path_.size(); ++i)
      remaining += path_[i]->getLenghtKM();
  }
  return remaining;
}

std::string Train::getStateName() const {
  if (state_)
    return state_->getName();
  return "Unknown";
}

std::string Train::getDepartureTimeStr() const {
  int h = departureHour_ / 60;
  int m = departureHour_ % 60;
  std::ostringstream oss;
  oss << std::setfill('0') << std::setw(2) << h << "h" << std::setfill('0')
      << std::setw(2) << m;
  return oss.str();
}
