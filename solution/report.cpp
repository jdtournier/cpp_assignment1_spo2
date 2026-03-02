#include <string>
#include <vector>
#include <fstream>
#include <stdexcept>

#include "report.h"
#include "debug.h"
#include "utils.h"


void write_report (const std::string& report_filename, const std::string& ppg_filename,
    const std::vector<double>& filtered_red, const std::vector<double>& filtered_ir)
{
  debug::log ("writing report to file \"" + report_filename + "\"...");
  std::ofstream outfile (report_filename);
  if (!outfile)
    throw std::runtime_error ("failed to open report file \"" + report_filename + "\"");

  auto red = get_min_max (filtered_red);
  auto ir = get_min_max (filtered_ir);

  double red_ac = red.max-red.min;
  double ir_ac = ir.max-ir.min;

  // formula: RR = (AC_red / DC_red) / (AC_ir / DC_ir)
  double RR = (red_ac / red.min) / (ir_ac / ir.min);

  // formula: SpO2 = 110 - 25 * RR
  double spo2 = 110.0 - (25.0 * RR);

  outfile
    << "PPG file: " << ppg_filename
    << "\nSamples available after filtering: " << filtered_red.size()
    << "\nRed signal: Peak = " << red.max << " Valley = " << red.min << " AC = " << red_ac << " DC = " << red.min
    << "\nIR signal: Peak = " << ir.max << " Valley = " << ir.min << " AC = " << ir_ac << " DC = " << ir.min
    << "\nRatio of Ratios (RR): " << RR
    << "\nEstimated SpO2: " << spo2 << "%\nStatus: ";

  if (spo2 < 90.0)
    outfile << "Critical";
  else if (spo2 < 95.0)
    outfile << "Low";
  else
    outfile << "Normal";

  outfile << "\n";

  debug::log ("report writen to file \"" + report_filename + "\" successfully");
}
