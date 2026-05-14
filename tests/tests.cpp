#include <functional>
#include <gtest/gtest.h>

#include "models.hpp"
#include "workshop.hpp"

std::string GetOutput(std::function<void(void)> f) {
  auto original_cout_buffer = std::cout.rdbuf();
  std::stringstream ss{};
  std::cout.rdbuf(ss.rdbuf());
  f();
  std::string s = ss.str();
  std::cout.rdbuf(original_cout_buffer);

  return s;
}

void ClearString(std::string &s) {
  s.erase(std::remove_if(s.begin(), s.end(),
                         [](unsigned char ch) { return !std::isalnum(ch); }),
          s.end());
}

models::Queues
MakeQueuesWithVector(const std::vector<std::vector<std::size_t>> &queues) {
  std::size_t k = 0;
  models::Queues res(queues.size());
  for (std::size_t i = 0; i < queues.size(); ++i) {
    auto &q = queues[i];
    res[i] = std::vector<models::Product>(q.size());
    for (std::size_t j = 0; j < q.size(); ++j) {
      res[i][j].index = k++;
      res[i][j].type = q[j];
    }
  }

  return res;
}

TEST(Workshop, FromExample) {
  models::Times times = {{3, 4}, {5, 6}};
  std::vector<std::vector<std::size_t>> queues = {{0, 1, 0}, {1, 0}};
  Workshop w{times, MakeQueuesWithVector(queues), 3};

  std::string ref =
      "start 0 0 0 0 start 0 3 1 1 finish 3 0 0 0 start 3 1 1 0 wait 3 0 1 1 1 "
      "finish 6 3 1 1 start 6 4 0 1 ready 6 3 1 finish 7 1 1 0 start 7 2 0 0 "
      "ready 7 1 0 finish 10 2 0 0 start 10 2 1 0 finish 11 4 0 1 start 11 0 1 "
      "1 wait 11 4 1 0 0 finish 14 2 1 0 start 14 4 1 0 ready 14 2 0 finish 17 "
      "0 1 1 ready 17 0 1 finish 18 4 1 0 ready 18 4 0 stop 18 ";
  ClearString(ref);

  std::string res = GetOutput([&w]() { w.ExecMachines(); });
  ClearString(res);

  ASSERT_EQ(ref, res);
}

TEST(Workshop, Easy1) {
  models::Times times = {{2}};
  std::vector<std::vector<std::size_t>> queues = {{0, 0}};
  Workshop w{times, MakeQueuesWithVector(queues), 2};
  std::string ref = "start 0 0 0 0 finish 2 0 0 0 start 2 1 0 0 ready 2 0 0 "
                    "finish 4 1 0 0 ready 4 1 0 stop 4 ";
  ClearString(ref);
  std::string res = GetOutput([&w]() { w.ExecMachines(); });
  ClearString(res);
  ASSERT_EQ(ref, res);
}

TEST(Workshop, Easy2) {
  models::Times times = {{1, 100}, {1, 100}};
  std::vector<std::vector<std::size_t>> queues = {{0}, {0}};
  Workshop w{times, MakeQueuesWithVector(queues), 3};
  std::string ref =
      "start 0000 start 0101 finish 1000 finish 1101 start 1010 start 1111fi"
      "nish101010finish101111ready10100ready10111stop101";
  ClearString(ref);
  std::string res = GetOutput([&w]() { w.ExecMachines(); });
  ClearString(res);
  ASSERT_EQ(ref, res);
}

TEST(Workshop, Easy3) {
  models::Times times = {{1, 1}, {100, 100}};
  std::vector<std::vector<std::size_t>> queues = {{0}, {0}};
  Workshop w{times, MakeQueuesWithVector(queues), 3};
  std::string ref = "start 0 0 0 0 start 0 1 0 1 finish 1 0 0 0 start 1 0 1 0 "
                    "finish 2 0 1 0 ready 2 0 0 finish 100 1 0 1 start 100 1 1 "
                    "0 finish 101 1 1 0 ready 101 1 0 stop 101 ";
  ClearString(ref);
  std::string res = GetOutput([&w]() { w.ExecMachines(); });
  ClearString(res);
  ASSERT_EQ(ref, res);
}
