#pragma once

#include <vector>

// Function to apply a 3-point moving average filter
std::vector<double> filter_moving_average (const std::vector<double>& vec);

// a lightweight structure to hold the values returned by the get_min_max()
// function:
struct MinMax {
  double min, max;
};

// Function to get minimum & maximum values of a vector of values:
MinMax get_min_max (const std::vector<double>& data);

