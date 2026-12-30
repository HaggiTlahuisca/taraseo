#pragma once

// Unified logger for TaraseoApp.exe that appends to the same taraseo.log used by
// taraseo.dll (UTF-16 LE with BOM, atomic FILE_APPEND_DATA) so Home > Diagnostics
// and the log file show a complete timeline of everything Taraseo does.

#include <filesystem>
#include <string>

namespace applog {

std::filesystem::path resolvePath();
void setPreferredPath(const std::filesystem::path &path);

void info(const std::string &message);
void warning(const std::string &message);
void error(const std::string &message);

} // namespace applog
