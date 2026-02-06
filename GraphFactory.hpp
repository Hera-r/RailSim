#ifndef GRAPHFACTORY_HPP
#define GRAPHFACTORY_HPP


#include <iostream>

#include "Node.hpp"
#include "Edge.hpp"


class GraphFactory {
public:
	static Node* createNode(const std::string& name) {
		return new Node(name);
	}

	static Edge* createEdge(int idVoisin, float lengthKm, float limit_speed) {
		return new Edge(idVoisin, lengthKm, limit_speed);
	}
};

#endif