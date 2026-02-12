#ifndef EDGE_HPP
#define EDGE_HPP

#include "Node.hpp"

class Node;
class Edge {
public:
	Edge(Node*	neighbor, float lengthKm, float limit_speed)
	: neighbor_(neighbor), lengthKm_(lengthKm), limit_speed_(limit_speed) { (void)neighbor_; }
	~Edge() {}

	float getLenghtKM() { return lengthKm_; }
	float getLimitSpeed() { return limit_speed_; }
	Node* getNeighbor() { return neighbor_; }

private:
	Node*	neighbor_;
	float	lengthKm_;
	float	limit_speed_;
};

#endif