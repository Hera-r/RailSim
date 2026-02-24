#include "Node.hpp"

int Node::nextId_ = 0;

Node::Node(const std::string &name)
    : id_(nextId_++), name_(name), train_(0), delayMinutes_(0) {}

Node::~Node() {}
