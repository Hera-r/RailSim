#include "Simulation.hpp"
#include "Edge.hpp"
#include "EventGenerator.hpp"
#include "NodeList.hpp"
#include "Pathfinder.hpp"
#include "Train.hpp"
#include "TrainStates.hpp"

#include <algorithm>
#include <cmath>
#include <iostream>

const double Simulation::TIME_STEP = 60.0;

Simulation::Simulation() { eventGenerator_ = new EventGenerator(); }

Simulation::~Simulation() { delete eventGenerator_; }

void Simulation::addTrain(Train *train) {
  if (train)
    trains_.push_back(train);
}

bool Simulation::isRailBlocked(Train *train, int edgeIndex) const {
  Edge *edge = train->getPath()[edgeIndex];
  Node *target = edge->getNeighbor();

  for (size_t i = 0; i < trains_.size(); ++i) {
    Train *other = trains_[i];
    if (other == train || other->hasArrived() || !other->hasStarted())
      continue;

    Edge *otherEdge = other->getCurrentEdge();
    if (!otherEdge)
      continue;

    if (otherEdge->getNeighbor() == target || otherEdge == edge) {
      double otherPos = other->getPositionOnEdge();
      double myPos = train->getPositionOnEdge();
      if (otherPos > myPos - 1.0 && otherPos < myPos + 2.0)
        return true;
    }
  }
  return false;
}

void Simulation::updateTrain(Train *train, double dt) {
  if (train->hasArrived())
    return;

  Edge *edge = train->getCurrentEdge();
  if (!edge) {
    train->setArrived(true);
    return;
  }

  if (train->getStopTimer() > 0) {
    train->getState()->update(*train, dt);
    return;
  }

  double distToEndOfEdge = edge->getLenghtKM() - train->getPositionOnEdge();

  double mass = train->getWeight() * 1000.0;
  double brakeForce = train->getMaxBrakeForce() * 1000.0;
  double deceleration = brakeForce / mass;
  double speed = train->getCurrentSpeed();
  double brakingDistance = 0.0;
  if (deceleration > 0.0)
    brakingDistance = (speed * speed) / (2.0 * deceleration * 3.6 * 3.6);

  bool blocked = isRailBlocked(train, train->getCurrentEdgeIndex());

  if (blocked && distToEndOfEdge < brakingDistance + 2.0) {
    if (train->getStateName() != "Braking")
      train->setState(new BrakingState());
  } else if (distToEndOfEdge <= brakingDistance + 0.5) {
    if (train->getStateName() != "Braking" &&
        train->getStateName() != "Stopped")
      train->setState(new BrakingState());
  } else if (speed < edge->getLimitSpeed() &&
             train->getStateName() != "Speed up") {
    train->setState(new SpeedUpState());
  } else if (speed >= edge->getLimitSpeed() &&
             train->getStateName() != "Maintain") {
    train->setState(new MaintainState());
  }

  train->getState()->update(*train, dt);

  if (train->getPositionOnEdge() >= edge->getLenghtKM()) {
    train->setPositionOnEdge(0.0);
    train->setCurrentEdgeIndex(train->getCurrentEdgeIndex() + 1);

    if (train->getCurrentEdgeIndex() >= (int)train->getPath().size()) {
      train->setArrived(true);
      train->setCurrentSpeed(0.0);
      train->setState(new StoppedState());
      return;
    }

    Edge *nextEdge = train->getCurrentEdge();
    if (nextEdge) {
      Node *nextNode = nextEdge->getNeighbor();
      if (nextNode && nextNode->getDelay() > 0) {
        train->setStopTimer(train->getStopDurationMinutes() +
                            nextNode->getDelay());
        train->setCurrentSpeed(0.0);
        train->setState(new StoppedState());
      } else if (train->getStopDurationMinutes() > 0) {
        bool isCity = (nextNode->getName().find("City") == 0);
        if (isCity) {
          train->setStopTimer(train->getStopDurationMinutes());
          train->setCurrentSpeed(0.0);
          train->setState(new StoppedState());
        }
      }
    }
  }
}

void Simulation::run() {
  std::vector<Edge *> allEdges;
  std::vector<Node *> allStations;
  std::vector<Node *> allNodes = NodeList::getInstance().allNodes();

  for (size_t i = 0; i < allNodes.size(); ++i) {
    if (allNodes[i]->getName().find("City") == 0)
      allStations.push_back(allNodes[i]);
    std::vector<Edge *> edges = allNodes[i]->getAllEdges();
    for (size_t j = 0; j < edges.size(); ++j)
      allEdges.push_back(edges[j]);
  }

  eventGenerator_->generateRandomEvents(allEdges, allStations);

  for (size_t i = 0; i < trains_.size(); ++i) {
    Train *train = trains_[i];
    std::vector<Edge *> path = Pathfinder::findShortestPath(
        train->getDepartureStation(), train->getArrivalStation());
    if (path.empty()) {
      std::cout << "Error: no path found for " << train->getName() << " from "
                << train->getNameDepartureStation() << " to "
                << train->getNameArrivalStation() << std::endl;
      continue;
    }
    train->setPath(path);
    train->setState(new SpeedUpState());
    train->setStarted(true);

    double totalDist = Pathfinder::getPathDistance(path);
    std::cout << train->getName() << ": route found (" << totalDist << " km, "
              << path.size() << " segments)" << std::endl;
  }

  int maxMinutes = 600;
  for (int minute = 0; minute < maxMinutes; ++minute) {
    bool allDone = true;

    for (size_t i = 0; i < trains_.size(); ++i) {
      Train *train = trains_[i];
      if (!train->hasStarted() || train->hasArrived())
        continue;
      allDone = false;

      updateTrain(train, TIME_STEP);
      train->setElapsedMinutes(minute + 1);

      Edge *edge = train->getCurrentEdge();
      if (edge) {
        SimLogEntry entry;
        entry.elapsedMinutes = minute + 1;

        const std::vector<Edge *> &path = train->getPath();
        int idx = train->getCurrentEdgeIndex();

        if (idx > 0) {
          entry.fromNode = path[idx - 1]->getNeighbor()->getName();
        } else {
          entry.fromNode = train->getNameDepartureStation();
        }
        entry.toNode = edge->getNeighbor()->getName();
        entry.distanceLeft = train->getTotalDistanceRemaining();
        entry.stateName = train->getStateName();
        entry.segmentLengthKm = (int)std::ceil(edge->getLenghtKM());
        entry.positionInSegment = (int)train->getPositionOnEdge();
        if (entry.positionInSegment >= entry.segmentLengthKm)
          entry.positionInSegment = entry.segmentLengthKm - 1;

        for (size_t j = 0; j < trains_.size(); ++j) {
          if (trains_[j] == train || !trains_[j]->hasStarted() ||
              trains_[j]->hasArrived())
            continue;
          Edge *otherEdge = trains_[j]->getCurrentEdge();
          if (otherEdge && otherEdge == edge) {
            int otherPos = (int)trains_[j]->getPositionOnEdge();
            entry.blockingPositions.push_back(otherPos);
          }
        }

        train->addLog(entry);
      }
    }

    if (allDone)
      break;
  }

  for (size_t i = 0; i < trains_.size(); ++i) {
    Train *train = trains_[i];
    std::string depTime = train->getDepartureTimeStr();
    std::string filename =
        OutputWriter::buildFilename(train->getName(), depTime);
    std::string travelTime =
        OutputWriter::formatTime(train->getElapsedMinutes());

    OutputWriter::writeResultFile(filename, train->getName(), travelTime,
                                  train->getLogs());
  }

  eventGenerator_->clearEvents();
}
