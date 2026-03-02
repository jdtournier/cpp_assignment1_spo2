#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <format>

#include <termviz.h>

#include "debug.h"
#include "ppg.h"

PPG load_PPG (const std::string& filename)
{
  debug::log ("loading PPG file \"" + filename + "\"...");
  PPG data;
  std::ifstream infile (filename);
  if (!infile)
    throw std::runtime_error ("failed to open file \"" + filename + "\"");

  std::string line;
  std::getline (infile, line);

  // check first line matches expected format:
  std::istringstream stream (line);
  std::string red_label, ir_label;
  stream >> red_label >> ir_label;
  if (red_label != "RED" || ir_label != "IR")
    throw std::runtime_error ("malformed PPG file \"" + filename + "\": first line should read \"RED IR\"");

  // read actual measurements line by line:
  while (std::getline (infile, line)) {
    std::istringstream stream (line);
    double red, ir;
    stream >> red >> ir;
    if (!stream)
      throw std::runtime_error ("error while reading data from PPG file \"" + filename + "\"");
    data.red.push_back(red);
    data.ir.push_back(ir);
  }
  debug::log (std::format ("read {} measurements from PPG file \"{}\"", data.red.size(), filename));

  if (debug::verbose_mode) {
    termviz::figure()
      .plot (data.red)
      .plot (data.ir);
  }

  return data;
}


