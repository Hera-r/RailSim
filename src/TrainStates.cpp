#include "TrainStates.hpp"
#include "Edge.hpp"
#include "Train.hpp"

static const double GRAVITY = 9.81;

void SpeedUpState::update(Train &train, double dt) {
  Edge *edge = train.getCurrentEdge();
  if (!edge)
    return;

  double mass = train.getWeight() * 1000.0;
  double frictionForce = train.getFrictionCoefficient() * mass * GRAVITY;
  double netForce = (train.getMaxAccelerationForce() * 1000.0) - frictionForce;
  double acceleration = netForce / mass;

  double speedLimit = edge->getLimitSpeed();
  double newSpeed = train.getCurrentSpeed() + acceleration * dt;

  if (newSpeed >= speedLimit) {
    newSpeed = speedLimit;
    train.setState(new MaintainState());
  }

  train.setCurrentSpeed(newSpeed);
  double distKm = (newSpeed * dt) / 3600.0;
  train.setPositionOnEdge(train.getPositionOnEdge() + distKm);
  train.addDistanceTraveled(distKm);
}

void MaintainState::update(Train &train, double dt) {
  Edge *edge = train.getCurrentEdge();
  if (!edge)
    return;

  double mass = train.getWeight() * 1000.0;
  double frictionForce = train.getFrictionCoefficient() * mass * GRAVITY;
  double netForce = (train.getMaxAccelerationForce() * 1000.0) - frictionForce;
  double acceleration = netForce / mass;

  double speedLimit = edge->getLimitSpeed();
  double speed = train.getCurrentSpeed();

  if (speed < speedLimit) {
    speed += acceleration * dt;
    if (speed > speedLimit)
      speed = speedLimit;
  } else if (speed > speedLimit) {
    speed = speedLimit;
  }

  train.setCurrentSpeed(speed);
  double distKm = (speed * dt) / 3600.0;
  train.setPositionOnEdge(train.getPositionOnEdge() + distKm);
  train.addDistanceTraveled(distKm);
}

void BrakingState::update(Train &train, double dt) {
  double mass = train.getWeight() * 1000.0;
  double brakeForce = train.getMaxBrakeForce() * 1000.0;
  double deceleration = brakeForce / mass;

  double speed = train.getCurrentSpeed();
  speed -= deceleration * dt;
  if (speed < 0.0)
    speed = 0.0;

  train.setCurrentSpeed(speed);
  double distKm = (speed * dt) / 3600.0;
  train.setPositionOnEdge(train.getPositionOnEdge() + distKm);
  train.addDistanceTraveled(distKm);

  if (speed <= 0.0) {
    train.setCurrentSpeed(0.0);
    train.setState(new StoppedState());
  }
}

void StoppedState::update(Train &train, double dt) {
  (void)dt;
  int timer = train.getStopTimer();
  if (timer > 0) {
    train.setStopTimer(timer - 1);
  }
}
