#pragma once

#include "models.hpp"

namespace reading {

class DataReader {

public:
  DataReader(const std::string &path) : m_file_path{path} {}
  std::string GetErrorMsg();
  int ReadFile();
  models::Queues GetQueues();
  models::Times GetTimes();
  std::size_t GetTypesCount();

private:
  std::string m_file_path;
  models::Queues m_queues;
  models::Times m_execution_times;
  std::string m_error_msg;
  std::size_t m_types_count;
};

} // namespace reading
