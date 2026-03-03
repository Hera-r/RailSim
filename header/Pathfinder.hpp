#ifndef PATHFINDER_HPP
#define PATHFINDER_HPP

#include <string>
#include <vector>

class Node;
class Edge;

class Pathfinder {
public:
  static std::vector<Edge *> findShortestPath(Node *from, Node *to);
  static double getPathDistance(const std::vector<Edge *> &path);
};

#endif
