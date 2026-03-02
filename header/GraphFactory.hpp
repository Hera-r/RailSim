#ifndef GRAPHFACTORY_HPP
#define GRAPHFACTORY_HPP

#include <iostream>

#include "Edge.hpp"
#include "Node.hpp"
#include "Train.hpp"

class GraphFactory {
public:
  static Node *createNode(const std::string &name) { return new Node(name); }

  static Edge *createEdge(Node *node, float lengthKm, float limit_speed) {
    return new Edge(node, lengthKm, limit_speed);
  }

  static Train *createTrain(const std::string &name, double weight,
                            double frictionCoefficient,
                            double maxAccelerationForce, double maxBrakeForce,
                            Node *departureStation, Node *arrivalStation,
                            int departureHour, int stopDurationMinutes) {
    return new Train(name, weight, frictionCoefficient, maxAccelerationForce,
                     maxBrakeForce, departureStation, arrivalStation,
                     departureHour, stopDurationMinutes);
  }
};

#endif