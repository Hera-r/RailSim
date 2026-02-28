#ifndef TRAIN_HPP
#define TRAIN_HPP

#include "Node.hpp"
#include "OutputWriter.hpp"
#include <iostream>
#include <vector>

class ITrainState;
class Edge;

class Train {
public:
  Train(const std::string &name, double weight, double frictionCoefficient,
        double maxAccelerationForce, double maxBrakeForce,
        Node *departureStation, Node *arrivalStation, int departureHour,
        int stopDurationMinutes);

  ~Train();

  const std::string &getName() const { return name_; }

  double getWeight() const { return weight_; }
  double getFrictionCoefficient() const { return frictionCoefficient_; }
  double getMaxAccelerationForce() const { return maxAccelerationForce_; }
  double getMaxBrakeForce() const { return maxBrakeForce_; }

  Node *getDepartureStation() const { return departureStation_; }
  Node *getArrivalStation() const { return arrivalStation_; }
  const std::string &getNameDepartureStation() const {
    return departureStation_->getName();
  }
  const std::string &getNameArrivalStation() const {
    return arrivalStation_->getName();
  }

  int getDepartureHour() const { return departureHour_; }
  int getStopDurationMinutes() const { return stopDurationMinutes_; }

  // Simulation state
  void setPath(const std::vector<Edge *> &path) { path_ = path; }
  const std::vector<Edge *> &getPath() const { return path_; }
  int getCurrentEdgeIndex() const { return currentEdgeIndex_; }
  void setCurrentEdgeIndex(int idx) { currentEdgeIndex_ = idx; }
  Edge *getCurrentEdge() const;

  double getCurrentSpeed() const { return currentSpeed_; }
  void setCurrentSpeed(double speed) { currentSpeed_ = speed; }

  double getPositionOnEdge() const { return positionOnEdge_; }
  void setPositionOnEdge(double pos) { positionOnEdge_ = pos; }

  double getTotalDistanceTraveled() const { return totalDistanceTraveled_; }
  void addDistanceTraveled(double d) { totalDistanceTraveled_ += d; }

  double getTotalDistanceRemaining() const;

  bool hasArrived() const { return arrived_; }
  void setArrived(bool v) { arrived_ = v; }

  int getStopTimer() const { return stopTimer_; }
  void setStopTimer(int t) { stopTimer_ = t; }

  bool hasStarted() const { return started_; }
  void setStarted(bool v) { started_ = v; }

  void setState(ITrainState *state) { state_ = state; }
  ITrainState *getState() const { return state_; }
  std::string getStateName() const;

  int getElapsedMinutes() const { return elapsedMinutes_; }
  void setElapsedMinutes(int m) { elapsedMinutes_ = m; }

  std::vector<SimLogEntry> &getLogs() { return logs_; }
  void addLog(const SimLogEntry &entry) { logs_.push_back(entry); }

  std::string getDepartureTimeStr() const;

private:
  std::string name_;
  double weight_;
  double frictionCoefficient_;
  double maxAccelerationForce_;
  double maxBrakeForce_;
  Node *departureStation_;
  Node *arrivalStation_;
  int departureHour_;
  int stopDurationMinutes_;

  // Simulation fields
  std::vector<Edge *> path_;
  int currentEdgeIndex_;
  double currentSpeed_;
  double positionOnEdge_;
  double totalDistanceTraveled_;
  bool arrived_;
  bool started_;
  int stopTimer_;
  int elapsedMinutes_;
  ITrainState *state_;
  std::vector<SimLogEntry> logs_;
};

#endif
