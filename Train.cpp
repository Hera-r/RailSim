#include "Train.hpp"


Train::Train(std::string name,
	double _weight,
	double _frictionCoefficient,
	double _maxAccelerationForce,
	double _maxBrakeForce,
	Node* departureStation,
	Node* arrivalStation,
	int _departureHour)
	: name(_name),
	weight(_weight),
	frictionCoefficient(_frictionCoefficient),
	maxAccelerationForce(_maxAccelerationForce),
	maxBrakeForce(_maxBrakeForce),
	_departureStation(0),
	_arrivalStation(0),
	departureHour(_departureHour),
	stopDurationMinutes(0) {}


Train::~Train() {}