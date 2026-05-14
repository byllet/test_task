#pragma once

#include <set>
#include <vector>

#include "models.hpp"

enum class EventType : int {
  MACHINE_START,
  MACHINE_FIND,
  MACHINE_END,
};

struct Event {
  EventType type;
  long long time;
  models::Product product;
  std::size_t on_machine;
};

bool operator<(const Event &e1, const Event &e2);

class Workshop {
public:
  Workshop(const models::Times &times, const models::Queues &init_queues,
           std::size_t types_count);
  void ExecMachines();

private:
  std::vector<models::Machine> m_machines;
  models::Times m_times;
  std::set<Event> m_events;
  std::size_t m_types_count;
};