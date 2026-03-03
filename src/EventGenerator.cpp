#include "EventGenerator.hpp"

#include <iostream>
#include <sstream>

SpeedReductionEvent::SpeedReductionEvent(Edge *edge, float factor)
    : edge_(edge), factor_(factor), originalSpeed_(0.0f) {}

void SpeedReductionEvent::apply() {
  originalSpeed_ = edge_->getLimitSpeed();
  edge_->setLimitSpeed(originalSpeed_ * factor_);
}

void SpeedReductionEvent::revert() { edge_->setLimitSpeed(originalSpeed_); }

std::string SpeedReductionEvent::describe() const {
  std::ostringstream oss;
  oss << "Speed reduction on rail segment (limit reduced to "
      << (factor_ * 100.0f) << "%)";
  return oss.str();
}

StationDelayEvent::StationDelayEvent(Node *station, int delayMinutes)
    : station_(station), delayMinutes_(delayMinutes), active_(false) {}

void StationDelayEvent::apply() {
  station_->setDelay(delayMinutes_);
  active_ = true;
}

void StationDelayEvent::revert() {
  if (active_) {
    station_->setDelay(0);
    active_ = false;
  }
}

std::string StationDelayEvent::describe() const {
  std::ostringstream oss;
  oss << "Station delay at " << station_->getName() << " (" << delayMinutes_
      << " min)";
  return oss.str();
}

EventGenerator::EventGenerator() { std::srand(std::time(0)); }

EventGenerator::~EventGenerator() { clearEvents(); }

void EventGenerator::generateRandomEvents(std::vector<Edge *> &edges,
                                          std::vector<Node *> &stations) {
  for (size_t i = 0; i < edges.size(); ++i) {
    if ((std::rand() % 100) < 10) {
      float factor = 0.5f + (std::rand() % 30) / 100.0f;
      IEvent *event = new SpeedReductionEvent(edges[i], factor);
      event->apply();
      activeEvents_.push_back(event);
      std::cout << "[Event] " << event->describe() << std::endl;
    }
  }

  for (size_t i = 0; i < stations.size(); ++i) {
    if ((std::rand() % 100) < 5) {
      int delay = 2 + (std::rand() % 8);
      IEvent *event = new StationDelayEvent(stations[i], delay);
      event->apply();
      activeEvents_.push_back(event);
      std::cout << "[Event] " << event->describe() << std::endl;
    }
  }
}

void EventGenerator::clearEvents() {
  for (size_t i = 0; i < activeEvents_.size(); ++i) {
    activeEvents_[i]->revert();
    delete activeEvents_[i];
  }
  activeEvents_.clear();
}
