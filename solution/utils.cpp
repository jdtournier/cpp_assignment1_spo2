#include <vector>
#include <stdexcept>

#include <termviz.h>

#include "debug.h"
#include "utils.h"

std::vector<double> filter_moving_average (const std::vector<double>& vec)
{
  if (vec.size() < 3)
    throw std::runtime_error ("vector supplied to filter_moving_average() is too small");

  std::vector<double> filtered (vec.size()-2);
  // We start at index 1 and end at size-1 to avoid out-of-bounds errors
  for (size_t i = 1; i < vec.size()-1; ++i)
    filtered[i-1] = (vec[i-1] + vec[i] + vec[i+1]) / 3.0;

  debug::log ("vector before & after filtering with moving average:");
  if (debug::verbose_mode)
    termviz::figure().plot (vec).plot (filtered);

  return filtered;
}




MinMax get_min_max (const std::vector<double>& data)
{
  if (data.empty())
    throw std::runtime_error ("get_min_max() called on empty vector");

  double min, max;
  min = max = data[0];
  for (int n = 1; n < data.size(); n++) {
    if (min > data[n])
      min = data[n];
    if (max < data[n])
      max = data[n];
  }

  return { min, max };
}
