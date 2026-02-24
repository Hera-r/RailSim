#ifndef NODE_HPP
#define NODE_HPP

#include <iostream>
#include <vector>

#include "Edge.hpp"

class Train;
class Node {
public:
  Node(const std::string &name_);
  ~Node();

  int getID() const { return id_; }
  const std::string &getName() const { return name_; }
  void setName(const std::string &name) { name_ = name; }

  void setTrain(Train *train) { train_ = train; }
  Train *getTrain() const { return train_; }

  void setDelay(int minutes) { delayMinutes_ = minutes; }
  int getDelay() const { return delayMinutes_; }

  void addEge(Edge *edge) {
    if (!edge)
      return;
    edgeList_.push_back(edge);
  }
  std::vector<Edge *> getAllEdges() const { return edgeList_; }

private:
  static int nextId_;
  int id_;
  std::string name_;
  std::vector<Edge *> edgeList_;
  Train *train_;
  int delayMinutes_;
};

#endif
