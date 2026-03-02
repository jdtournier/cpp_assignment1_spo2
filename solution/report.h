#pragma once

#include <string>

void write_report (const std::string& report_filename, const std::string& ppg_filename,
    const std::vector<double>& filtered_red, const std::vector<double>& filtered_ir);
