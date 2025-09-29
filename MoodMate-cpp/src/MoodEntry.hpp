#pragma once

#include <string>
#include <chrono>

struct MoodEntry {
  std::chrono::system_clock::time_point timestamp;
  std::string mood;
  std::string note;
  std::string tagsCsv; // comma-separated tags (optional)

  static MoodEntry forToday(const std::string& mood, const std::string& note);
};


