#ifndef TRAIN_HPP
#define TRAIN_HPP

#include <iostream>
#include "Node.hpp"


class Node;
class Train {
public:
	Train(const std::string& name,
		double weight,
		double frictionCoefficient,
		double maxAccelerationForce,
		double maxBrakeForce,
		Node* departureStation_,
		Node* arrivalStation,
		int departureHour);

	~Train();

	const std::string& getName() const { return name_; }

	double getWeight() const { return weight_; }
	double getFrictionCoefficient() const { return frictionCoefficient_; }
	double getMaxAccelerationForce() const { return maxAccelerationForce_; }
	double getMaxBrakeForce() const { return maxBrakeForce_; }

	const std::string& getNameDepartureStation() const { return  departureStation_->getName(); }
	const std::string& getNameArrivalStation() const { return arrivalStation_->getName(); }

	int getDepartureHour() const { return departureHour_; }
	int getStopDurationMinutes() const { return stopDurationMinutes_; }

private:
	std::string name_;
	double      weight_;
	double      frictionCoefficient_;
	double      maxAccelerationForce_;
	double      maxBrakeForce_;
	Node*       departureStation_;
	Node*       arrivalStation_;
	int         departureHour_;
	int         stopDurationMinutes_;
};

#endif
