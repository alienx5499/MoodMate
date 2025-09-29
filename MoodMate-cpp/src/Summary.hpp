#pragma once

#include <vector>
#include <map>
#include <string>
#include "MoodEntry.hpp"

struct WeeklySummary {
  std::map<std::string, int> moodCounts;
  int total = 0;
};

WeeklySummary summarizeWeek(const std::vector<MoodEntry>& entries);
std::string renderWeeklySummary(const WeeklySummary& summary);


