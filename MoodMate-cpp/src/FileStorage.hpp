#pragma once

#include <string>
#include <vector>
#include "MoodEntry.hpp"

class FileStorage {
public:
  explicit FileStorage(const std::string& dataDirectory);
  void append(const MoodEntry& entry);
  std::vector<MoodEntry> readAll() const;
  std::vector<MoodEntry> readLastDays(int days) const;

private:
  std::string dataDir;
  std::string logFile() const;
};


