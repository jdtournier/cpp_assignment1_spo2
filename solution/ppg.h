#pragma once

#include <vector>
#include <string>

struct PPG {
  std::vector<double> red, ir;
};

PPG load_PPG (const std::string& filename);

