#include "models.hpp"

namespace models {
bool Machine::QEmpty() const { return m_queue.empty(); }

std::size_t Machine::QSize() const { return m_queue.size(); }

void Machine::PushProduct(long long time, const Product &product) {
  m_time = std::max(time, m_time);
  m_queue.push({m_time, product});

  m_time += m_execution_times[product.type];
  m_q_time += m_execution_times[product.type];
}

void Machine::PopProduct() {
  m_q_time -= m_execution_times[m_queue.front().product.type];
  m_queue.pop();
}

std::optional<Product> Machine::FrontProduct() {
  if (m_queue.empty())
    return std::nullopt;

  return m_queue.front().product;
}

long long Machine::TimeFirstProductStart() const {
  return m_queue.front().time;
}
long long Machine::TimeLastProductStart() const { return m_queue.back().time; }

long long Machine::TimeLastProductEnd() const {
  return m_queue.back().time + m_execution_times[m_queue.back().product.type];
}

bool Machine::IsWorking(long long time) const { return time < m_time; }

long long Machine::ProductTypeTime(std::size_t product_type) const {
  return m_execution_times[product_type];
}

long long Machine::QTime() const { return m_q_time; }

} // namespace models
