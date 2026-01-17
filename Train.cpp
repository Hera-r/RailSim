#include "Train.hpp"


Train::Train(const std::string& name,
			 double weight,
			 double frictionCoefficient,
			 double maxAccelerationForce,
			 double maxBrakeForce,
			 Node* departureStation,
			 Node* arrivalStation,
			 int departureHour)
	: name_(name),
	  weight_(weight),
	  frictionCoefficient_(frictionCoefficient),
	  maxAccelerationForce_(maxAccelerationForce),
	  maxBrakeForce_(maxBrakeForce),
	  departureStation_(departureStation),
	  arrivalStation_(arrivalStation),
	  departureHour_(departureHour),
	  stopDurationMinutes_(0) {}


Train::~Train() {}
