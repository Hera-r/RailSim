#ifndef GRAPHFACTORY_HPP
#define GRAPHFACTORY_HPP


#include <iostream>

#include "Node.hpp"


class Edge;
class GraphFactory {
public:
	static Node* createNode(const std::string& name) {
		return new Node(name);
	}

	static Edge* createEdge(Node* node, float lengthKm, float limit_speed) {
		return new Edge(node, lengthKm, limit_speed);
	}
};

#endif