#include "data_reader.hpp"
#include "models.hpp"
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace reading {

namespace {

int ReadNM(std::ifstream &file, int &n, int &m, std::string &error_line) {
  std::string line;
  if (!std::getline(file, line)) {
    error_line = "Unexpected end of file";
    return 0;
  }

  std::istringstream iss(line);
  if (!(iss >> m >> n)) {
    error_line = line;
    return 0;
  }

  int extra;
  if (iss >> extra) {
    error_line = line;
    return 0;
  }

  if (m < 1 || m > 100 || n < 1 || n > 100) {
    error_line = line;
    return 0;
  }

  return 1;
}

int ReadTimes(std::ifstream &file,
              std::vector<std::vector<int>> &execution_times,
              std::string &error_line) {
  int n = execution_times.size();
  int types = execution_times[0].size();

  for (int i = 0; i < types; ++i) {
    std::string line;
    if (!std::getline(file, line)) {
      error_line = "Unexpected end of file while reading execution times";
      return 0;
    }

    std::istringstream iss(line);
    std::vector<int> row(n);

    for (int j = 0; j < n; ++j) {
      if (!(iss >> row[j])) {
        error_line = line;
        return 0;
      }

      if (row[j] < 0 || row[j] > 10000) {
        error_line = line;
        return 0;
      }
    }

    int extra;
    if (iss >> extra) {
      error_line = line;
      return 0;
    }

    for (int j = 0; j < n; ++j) {
      execution_times[j][i] = row[j];
    }
  }

  return 1;
}

int ReadQueues(std::ifstream &file,
               std::vector<std::vector<models::Product>> &queues,
               int types_count, std::string &error_line) {
  std::size_t k = 0;

  for (std::size_t machine_idx = 0; machine_idx < queues.size();
       ++machine_idx) {
    std::string line;
    if (!std::getline(file, line)) {
      error_line = "Unexpected end of file while reading queues";
      return 0;
    }

    std::istringstream iss(line);

    int q;
    if (!(iss >> q)) {
      error_line = line;
      return 0;
    }

    if (q < 0) {
      error_line = line;
      return 0;
    }

    auto &machine_queue = queues[machine_idx];
    machine_queue = std::vector<models::Product>(q);

    for (auto &product : machine_queue) {
      int type;
      if (!(iss >> type)) {
        error_line = line;
        return 0;
      }

      if (type < 0 || type > types_count - 1) {
        error_line = line;
        return 0;
      }

      product.index = k++;
      product.type = type;
    }

    int extra;
    if (iss >> extra) {
      error_line = line;
      return 0;
    }
  }

  return 1;
}

} // namespace

int DataReader::ReadFile() {
  std::ifstream file{m_file_path};

  if (!file) {
    m_error_msg = "Cant open file " + m_file_path;
    std::cerr << m_error_msg << std::endl;
    return 0;
  }

  int n, m;
  std::string error_line;

  if (!ReadNM(file, n, m, error_line)) {
    if (!error_line.empty())
      m_error_msg = error_line;

    return 0;
  }

  m_types_count = m;

  m_execution_times = std::vector<std::vector<int>>(n, std::vector<int>(m - 1));
  if (!ReadTimes(file, m_execution_times, error_line)) {
    if (!error_line.empty())
      m_error_msg = error_line;
    return 0;
  }

  m_queues = std::vector<std::vector<models::Product>>(n);
  if (!ReadQueues(file, m_queues, m_types_count, error_line)) {
    if (!error_line.empty())
      m_error_msg = error_line;
    return 0;
  }

  std::string leftover;
  if (file >> leftover) {
    std::cerr << leftover << std::endl;
    return 0;
  }

  return 1;
}

std::string DataReader::GetErrorMsg() { return m_error_msg; }

models::Queues DataReader::GetQueues() { return m_queues; }

models::Times DataReader::GetTimes() { return m_execution_times; }

std::size_t DataReader::GetTypesCount() { return m_types_count; }

} // namespace reading

// #include "data_reader.hpp"
// #include "models.hpp"
// #include <fstream>
// #include <iostream>
// #include <vector>

// namespace reading {

// namespace {
// int ReadNM(std::ifstream &file, int &n, int &m) {
//   try {
//     file >> m >> n;
//   } catch (...) {
//   }
//   return 1;
// }

// int ReadTimes(std::ifstream &file,
//               std::vector<std::vector<int>> &execution_times) {
//   for (std::size_t j = 0; j < execution_times[0].size(); ++j) {
//     for (std::size_t i = 0; i < execution_times.size(); ++i) {
//       auto &time = execution_times[i][j];
//       file >> time;
//     }
//   }

//   return 1;
// }

// int ReadQueues(std::ifstream &file,
//                std::vector<std::vector<models::Product>> &queues) {
//   std::size_t k = 0;
//   for (auto &machine_queue : queues) {
//     int q;
//     file >> q;
//     machine_queue = std::vector<models::Product>(q);
//     for (auto &prouct : machine_queue) {
//       prouct.index = k++;
//       file >> prouct.type;
//     }
//   }

//   return 1;
// }
// } // namespace

// int DataReader::ReadFile() {
//   std::ifstream file{m_file_path};

//   if (!file) {
//     m_error_msg = "Cant open file " + m_file_path;
//     return 0;
//   }

//   int n, m;
//   if (!ReadNM(file, n, m)) {
//     return 0;
//   }

//   m_types_count = m;

//   m_execution_times = std::vector<std::vector<int>>(n, std::vector<int>(m -
//   1)); if (!ReadTimes(file, m_execution_times)) {
//     return 0;
//   }

//   m_queues = std::vector<std::vector<models::Product>>(n);
//   if (!ReadQueues(file, m_queues)) {
//     return 0;
//   }

//   return 1;
// }

// std::string DataReader::GetErrorMsg() { return m_error_msg; }

// models::Queues DataReader::GetQueues() { return m_queues; }

// models::Times DataReader::GetTimes() { return m_execution_times; }

// std::size_t DataReader::GetTypesCount() { return m_types_count; }

// } // namespace reading