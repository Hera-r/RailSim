#ifndef NODELIST_HPP
#define NODELIST_HPP


#include <vector>

#include "Node.hpp"
#include "utils.hpp"


class NodeList {
private:
		static NodeList* instance;
		std::vector<Node*> node_;
		NodeList() {}

public:
		static NodeList& getInstance() {
				static NodeList instance;
				return instance;
		}

		void    addNode(Node* node) {
				if (node)
						node_.push_back(node);
		}

		Node* findNode(Node* node) {
				return findInList(node_, node);
		}

		Node* findNodeName(std::string& name) {
				return findByName(node_, name);
		}
		std::vector<Node*> allNodes() { return node_; }
};

#endif