#ifndef EDGE_HPP
#define EDGE_HPP

class Node;
class Edge {
public:
  Edge(Node *neighbor, float lengthKm, float limit_speed)
      : neighbor_(neighbor), lengthKm_(lengthKm), limit_speed_(limit_speed) {}
  ~Edge() {}

  float getLenghtKM() const { return lengthKm_; }
  float getLimitSpeed() const { return limit_speed_; }
  void setLimitSpeed(float speed) { limit_speed_ = speed; }
  Node *getNeighbor() const { return neighbor_; }

private:
  Node *neighbor_;
  float lengthKm_;
  float limit_speed_;
};

#endif