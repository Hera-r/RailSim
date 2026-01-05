#ifndef TRAIN_HPP
#define TRAIN_HPP

#include <iostream>

#include "Node.hpp"


class Train {
private:
	std::string name;
	double		weight;
	double		frictionCoefficient;
	double		maxAccelerationForce;
	double		maxBrakeForce;
	Node*		_departureStation;
	Node*		_arrivalStation;
	int			departureHour;
	int			stopDurationMinutes;

public:
	Train();
	~Train();
	
	const std::string& getName() const { return name; }
	
	double getWeight() { return weight; }
	double getFrictionCoefficient() { return frictionCoefficient; }
	double getMaxAccelerationForce() { return maxAccelerationForce; }
	double getMaxBrakeForce() { return maxBrakeForce; }

	const std::string& getNameDepartureStation() const { return _departureStation->getName(); }
	const std::string& getNameArrivalStation() const { return _arrivalStation->getName(); }

	int getDepartureHour() { return departureHour; }
	int getStopDurationMinutes() { return stopDurationMinutes; }

};

#endif