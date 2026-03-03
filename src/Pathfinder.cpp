#include "Pathfinder.hpp"
#include "Edge.hpp"
#include "Node.hpp"
#include "NodeList.hpp"

#include <algorithm>
#include <functional>
#include <limits>
#include <queue>
#include <unordered_map>

std::vector<Edge *> Pathfinder::findShortestPath(Node *from, Node *to) {
  std::vector<Edge *> result;
  if (!from || !to)
    return result;

  std::unordered_map<std::string, double> distance;
  std::unordered_map<std::string, Edge *> prevEdge;
  std::unordered_map<std::string, Node *> prevNode;

  for (size_t i = 0; i < NodeList::getInstance().allNodes().size(); ++i) {
    Node *n = NodeList::getInstance().allNodes()[i];
    distance[n->getName()] = std::numeric_limits<double>::max();
  }
  distance[from->getName()] = 0.0;

  using PQItem = std::pair<double, Node *>;
  std::priority_queue<PQItem, std::vector<PQItem>, std::greater<PQItem>> Q;
  Q.push(std::make_pair(0.0, from));

  while (!Q.empty()) {
    double dist = Q.top().first;
    Node *current = Q.top().second;
    Q.pop();

    if (dist > distance[current->getName()])
      continue;

    if (current->getName() == to->getName())
      break;

    std::vector<Edge *> edges = current->getAllEdges();
    for (size_t i = 0; i < edges.size(); ++i) {
      Node *neighbor = edges[i]->getNeighbor();
      double newDist = dist + edges[i]->getLenghtKM();

      if (newDist < distance[neighbor->getName()]) {
        distance[neighbor->getName()] = newDist;
        prevEdge[neighbor->getName()] = edges[i];
        prevNode[neighbor->getName()] = current;
        Q.push(std::make_pair(newDist, neighbor));
      }
    }
  }

  if (distance[to->getName()] == std::numeric_limits<double>::max())
    return result;

  std::vector<Edge *> reversePath;
  std::string currentName = to->getName();
  while (currentName != from->getName()) {
    if (prevEdge.find(currentName) == prevEdge.end())
      return std::vector<Edge *>();
    reversePath.push_back(prevEdge[currentName]);
    currentName = prevNode[currentName]->getName();
  }

  for (int i = (int)reversePath.size() - 1; i >= 0; --i)
    result.push_back(reversePath[i]);

  return result;
}

double Pathfinder::getPathDistance(const std::vector<Edge *> &path) {
  double total = 0.0;
  for (size_t i = 0; i < path.size(); ++i)
    total += path[i]->getLenghtKM();
  return total;
}
