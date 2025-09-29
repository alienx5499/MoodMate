#include "Summary.hpp"
#include <algorithm>
#include <sstream>

using namespace std;

WeeklySummary summarizeWeek(const vector<MoodEntry>& entries) {
  WeeklySummary s;
  for (const auto& e : entries) {
    s.moodCounts[e.mood] += 1;
    s.total += 1;
  }
  return s;
}

static string bar(int count, int maxCount, int width = 20) {
  if (maxCount <= 0) return string(width, ' ');
  int filled = static_cast<int>( (double)count / (double)maxCount * width + 0.5 );
  if (filled < 0) filled = 0; if (filled > width) filled = width;
  return string(filled, '#') + string(width - filled, ' ');
}

string renderWeeklySummary(const WeeklySummary& summary) {
  if (summary.total == 0) return "No logs in the last 7 days.";
  int maxCount = 0;
  for (const auto& kv : summary.moodCounts) maxCount = std::max(maxCount, kv.second);

  // sort by frequency desc
  std::vector<std::pair<std::string,int>> rows(summary.moodCounts.begin(), summary.moodCounts.end());
  std::stable_sort(rows.begin(), rows.end(), [](const auto& a, const auto& b){
    if (a.second != b.second) return a.second > b.second;
    return a.first < b.first;
  });

  std::ostringstream oss;
  oss << "Weekly Mood Summary (" << summary.total << " entries)\n";
  for (const auto& kv : rows) {
    oss << "  " << kv.first << ": " << kv.second << " " << bar(kv.second, maxCount) << "\n";
  }
  return oss.str();
}


