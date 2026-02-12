#ifndef NODE_HPP
#define NODE_HPP


#include <iostream>
#include <vector>

#include "Edge.hpp"

class Train;
class Node {
public:
	Node(const std::string& name_);
	~Node();

	int getID() const { return id_; }
	const std::string& getName() const { return name_; }
	void setName(const std::string& name) { name_ = name; }

	void setTrain(Train* train) { train_ = train; }

	void addEge(Edge* edge) {
		if (!edge) return ;
		edgeList_.push_back(edge);
	}
	std::vector<Edge*> getAllEdges() { return edgeList_; }

private:
	static int 			nextId_;
	int					id_;
	std::string			name_;
	std::vector<Edge*>  edgeList_;
	Train* 				train_;
};

#endif


