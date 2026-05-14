#pragma once

#include <optional>
#include <queue>
#include <vector>

namespace models {

struct Product {
  std::size_t index;
  std::size_t type;
};

class Machine {
public:
  Machine(const std::vector<int> &execution_times)
      : m_execution_times{execution_times} {}

  bool QEmpty() const;
  std::size_t QSize() const;
  long long QTime() const;

  void PushProduct(long long time, const Product &product);
  void PopProduct();
  std::optional<Product> FrontProduct();

  bool IsWorking(long long time) const;

  long long ProductTypeTime(std::size_t product_type) const;

  long long TimeFirstProductStart() const;
  long long TimeLastProductStart() const;
  long long TimeLastProductEnd() const;

private:
  struct TimedProduct {
    long long time;
    Product product;
  };

  std::queue<TimedProduct> m_queue;
  std::vector<int> m_execution_times;
  long long m_time = 0;
  bool m_is_working = false;
  long long m_q_time = 0;
};

using Queues = std::vector<std::vector<models::Product>>;
using Times = std::vector<std::vector<int>>;

} // namespace models
