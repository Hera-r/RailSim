#ifndef IEVENT_HPP
#define IEVENT_HPP

#include <string>

class IEvent {
public:
  virtual ~IEvent() {}
  virtual void apply() = 0;
  virtual void revert() = 0;
  virtual std::string describe() const = 0;
};

#endif
