#include "workshop.hpp"

#include "models.hpp"

#include <algorithm>
#include <iostream>
#include <limits>
#include <optional>

bool operator<(const Event &e1, const Event &e2) {
  if (e1.time != e2.time)
    return e1.time < e2.time;
  if (e1.type != e2.type)
    return e1.type > e2.type;
  if (e1.on_machine != e2.on_machine)
    return e1.on_machine < e2.on_machine;

  return e1.product.index < e2.product.index;
}

std::optional<std::size_t> GetNextType(std::size_t current_type,
                                       std::size_t types_count) {
  if (current_type + 1 == types_count) {
    return std::nullopt;
  }

  return current_type + 1;
}

Workshop::Workshop(const models::Times &times,
                   const models::Queues &init_queues, std::size_t types_count)
    : m_machines{}, m_times{times}, m_events{}, m_types_count{types_count} {
  m_machines.reserve(times.size());

  for (std::size_t i = 0; i < times.size(); ++i) {
    m_machines.emplace_back(times[i]);
  }

  for (std::size_t i = 0; i < init_queues.size(); ++i) {
    auto &machine = m_machines[i];

    const auto &q = init_queues[i];
    for (const auto &product : q) {

      machine.PushProduct(0, product);
      m_events.insert(Event{EventType::MACHINE_START,
                            machine.TimeLastProductStart(), product, i});

      auto next_type = GetNextType(product.type, m_types_count);
      if (!next_type)
        continue;

      models::Product next_product{product.index, *next_type};
      m_events.insert(Event{EventType::MACHINE_END,
                            machine.TimeLastProductEnd(), next_product, i});
    }
  }
}

std::size_t FindNextMachine(const std::vector<models::Machine> &machines) {
  std::size_t min = 0;
  long long min_time = std::numeric_limits<long long>::max();

  for (std::size_t i = 0; i < machines.size(); ++i) {
    const auto &m = machines[i];

    long long dt = m.QTime();

    if (dt < min_time) {
      min = i;
      min_time = dt;
    }
  }

  return min;
}

struct OutputEvent {
  enum class OutputEventType { FINISH, START, WAIT, READY, STOP } type;
  long long time;
  std::size_t k;
  std::size_t i;
  std::size_t j;
  std::size_t p;
};

void ShowOutput(std::vector<OutputEvent> &output_events) {
  std::sort(output_events.begin(), output_events.end(),
            [](const auto &e1, const auto &e2) {
              if (e1.time != e2.time) {
                return e1.time < e2.time;
              } else if (e1.type != e2.type) {
                return e1.type < e2.type;
              } else if (e1.j != e2.j)
                return e1.j < e2.j;
              return e1.k < e2.k;
            });

  for (auto &event : output_events) {
    switch (event.type) {
    case OutputEvent::OutputEventType::FINISH:
      std::cout << "finish " << event.time << ' ' << event.k << ' ' << event.i
                << ' ' << event.j << '\n';
      break;
    case OutputEvent::OutputEventType::START:
      std::cout << "start " << event.time << ' ' << event.k << ' ' << event.i
                << ' ' << event.j << '\n';
      break;
    case OutputEvent::OutputEventType::WAIT:
      std::cout << "wait " << event.time << ' ' << event.k << ' ' << event.i
                << ' ' << event.j << ' ' << event.p << '\n';
      break;
    case OutputEvent::OutputEventType::READY:
      std::cout << "ready " << event.time << ' ' << event.k << ' ' << event.j
                << '\n';
      break;
    case OutputEvent::OutputEventType::STOP:
      std::cout << "stop " << event.time << '\n';
      break;
    }
  }
}

void Workshop::ExecMachines() {
  std::vector<OutputEvent> output_events;

  long long last = 0;
  while (!m_events.empty()) {
    const auto event = *m_events.begin();
    m_events.erase(m_events.begin());
    last = std::max(last, event.time);
    auto &product = event.product;

    switch (event.type) {
    case EventType::MACHINE_START: {
      m_machines[event.on_machine].PopProduct();
      output_events.push_back({OutputEvent::OutputEventType::START,
                               .time = event.time, .k = product.index,
                               .i = product.type, .j = event.on_machine});
      break;
    }
    case EventType::MACHINE_END: {
      const auto &[_, _, cur_product, _] = event;
      auto new_type = GetNextType(cur_product.type, m_types_count);
      output_events.push_back({OutputEvent::OutputEventType::FINISH,
                               .time = event.time, .k = product.index,
                               .i = product.type - 1, .j = event.on_machine});

      if (!new_type) {
        output_events.push_back({OutputEvent::OutputEventType::READY,
                                 .time = event.time, .k = product.index,
                                 .j = event.on_machine});
        continue;
      }
      m_events.insert(
          {EventType::MACHINE_FIND, event.time, cur_product, event.on_machine});
      break;
    }
    case EventType::MACHINE_FIND: {
      std::size_t new_machine_idx = FindNextMachine(m_machines);
      auto &new_machine = m_machines[new_machine_idx];

      if (new_machine.IsWorking(event.time))
        output_events.push_back({OutputEvent::OutputEventType::WAIT,
                                 .time = event.time, .k = product.index,
                                 .i = product.type, .j = new_machine_idx,
                                 .p = new_machine.QSize()});

      new_machine.PushProduct(event.time, product);

      m_events.insert({EventType::MACHINE_START,
                       new_machine.TimeLastProductStart(), product,
                       new_machine_idx});
      auto new_type = *GetNextType(product.type, m_types_count);

      m_events.insert({EventType::MACHINE_END,
                       new_machine.TimeLastProductEnd(),
                       {product.index, new_type},
                       new_machine_idx});
    }
    }
  }

  output_events.push_back({OutputEvent::OutputEventType::STOP, .time = last});

  ShowOutput(output_events);
}
