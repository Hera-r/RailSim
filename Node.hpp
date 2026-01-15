#ifndef NODE_HPP
#define NODE_HPP


#include <iostream>
#include <vector>

#include "Edge.hpp"


class Node {
private:
	static int 			nextId_;
	int					id_;
	std::string			name_;
	std::vector<Edge*>  edgeList_;
	Train* 				train_;

public:
	Node(const std::string& name_);
	~Node();

	int getID() const { return id_; }
	void setTrain(Train* train) { train_ = train; }
	void setName(const std::string& name) { name_ = name; }
	const std::string& getName() const { return name_; }

	void addEge(Edge* edge) {
		if (!edge) return ;
		edgeList_.push_back(edge);
	}

};

#endif


