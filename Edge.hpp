#ifndef EDGE_HPP
#include EDGE_HPP

#include "Node.hpp"


class Edge {
public:
	Edge(Node*	neighbor, float lenghtKm, float limit_speed);
	: neighbor_(0), lengthKm_(lengthKm), limit_speed_(limit_speed) {}
	~Edge();

	float getLenghtKM() { return lengthKm_; }
	float getLimitSpeed() { return limit_speed_; }

private:
	Node*	neighbor_;
	float	lengthKm_;
	float	limit_speed_;
};

#endif