#ifndef EVENTGENERATOR_HPP
#define EVENTGENERATOR_HPP

#include "Edge.hpp"
#include "IEvent.hpp"
#include "Node.hpp"
#include <cstdlib>
#include <ctime>
#include <vector>

class SpeedReductionEvent : public IEvent {
public:
  SpeedReductionEvent(Edge *edge, float factor);
  void apply();
  void revert();
  std::string describe() const;

private:
  Edge *edge_;
  float factor_;
  float originalSpeed_;
};

class StationDelayEvent : public IEvent {
public:
  StationDelayEvent(Node *station, int delayMinutes);
  void apply();
  void revert();
  std::string describe() const;

private:
  Node *station_;
  int delayMinutes_;
  bool active_;
};

class EventGenerator {
public:
  EventGenerator();
  ~EventGenerator();

  void generateRandomEvents(std::vector<Edge *> &edges,
                            std::vector<Node *> &stations);
  std::vector<IEvent *> &getActiveEvents() { return activeEvents_; }
  void clearEvents();

private:
  std::vector<IEvent *> activeEvents_;
};

#endif
