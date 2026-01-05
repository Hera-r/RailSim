#include "Node.hpp"


int Node::_ID = 0;


Node::Node(const std::string& _name) : id(_ID++), name(_name), train(0) {}


Node::~Node() {}
