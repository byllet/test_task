#include <iostream>

#include "data_reader.hpp"
#include "workshop.hpp"

int main(int argc, char **argv) {

  if (argc < 2) {
    std::cout << "Usage: ./app <path to input file>\n";
    return 0;
  }

  std::string path = argv[1];
  reading::DataReader reader(path);
  if (!reader.ReadFile()) {
    std::cout << "Error: " << reader.GetErrorMsg() << '\n';
    return 0;
  }
  Workshop workshop(reader.GetTimes(), reader.GetQueues(),
                    reader.GetTypesCount());
  workshop.ExecMachines();

  return 0;
}