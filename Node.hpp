#ifndef NODE_HPP
#define NODE_HPP


#include <iostream>
#include <vector>

#include "Edge.hpp"


class Node {
private:
	static int 			_ID
	int					id;
	std::string			name;
	std::vector<Edge*>  edgeList;
	Train* 				train;

public:
	Node(const std::string& _name);
	~Node();

	int getID() const { return id; }
	void setTrainID(int _tId) { trainID = _tId; }
	void setName(const std::string& _name) { name = _name; }
	const std::string& getName() const { return name; }

	void addEge(Edge* _edge) {
		if (!_edge) return ;
		edgeList.push_back(_edge);
	}

};


#endif


