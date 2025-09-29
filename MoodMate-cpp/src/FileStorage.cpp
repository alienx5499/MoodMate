#include "FileStorage.hpp"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <stdexcept>

using namespace std;
namespace fs = std::filesystem;

static string toIso8601(const std::chrono::system_clock::time_point& tp) {
  std::time_t t = std::chrono::system_clock::to_time_t(tp);
  std::tm tm{};
#if defined(_WIN32)
  gmtime_s(&tm, &t);
#else
  gmtime_r(&t, &tm);
#endif
  std::ostringstream oss;
  oss << std::put_time(&tm, "%Y-%m-%dT%H:%M:%SZ");
  return oss.str();
}

static std::chrono::system_clock::time_point parseIso8601(const string& s) {
  std::tm tm{};
  std::istringstream iss(s);
  iss >> std::get_time(&tm, "%Y-%m-%dT%H:%M:%SZ");
  if (iss.fail()) throw std::runtime_error("Invalid timestamp: " + s);
  time_t t = timegm(&tm);
  return std::chrono::system_clock::from_time_t(t);
}

MoodEntry MoodEntry::forToday(const string& mood, const string& note) {
  MoodEntry e; e.timestamp = std::chrono::system_clock::now(); e.mood = mood; e.note = note; return e;
}

FileStorage::FileStorage(const std::string& dataDirectory) : dataDir(dataDirectory) {
  try {
    fs::path p(dataDir);
    if (!fs::exists(p)) {
      fs::create_directories(p);
    }
  } catch (...) {
    // Fallback: ignore if std::filesystem not fully available
  }
}

std::string FileStorage::logFile() const {
  try {
    fs::path p(dataDir);
    return (p / "mood_log.csv").string();
  } catch (...) {
    return dataDir + "/mood_log.csv";
  }
}

void FileStorage::append(const MoodEntry& entry) {
  ofstream out(logFile(), ios::app);
  if (!out) throw runtime_error("Unable to open log file for append");
  string ts = toIso8601(entry.timestamp);
  // CSV: timestamp,mood,note,tags (note quoted)
  out << ts << "," << entry.mood << ",\"";
  for (char c : entry.note) {
    if (c == '"') out << '"';
    out << c;
  }
  out << "\",";
  // tags (not quoted, simple csv)
  out << entry.tagsCsv << "\n";
}

vector<MoodEntry> FileStorage::readAll() const {
  vector<MoodEntry> items;
  ifstream in(logFile());
  if (!in) return items;
  string line;
  while (getline(in, line)) {
    if (line.empty()) continue;
    // naive CSV parse: timestamp,mood,"note",tags
    size_t first = line.find(','); if (first == string::npos) continue;
    size_t second = line.find(',', first + 1); if (second == string::npos) continue;
    string ts = line.substr(0, first);
    string mood = line.substr(first + 1, second - first - 1);
    string note;
    string tags;
    if (second + 1 < line.size() && line[second + 1] == '"') {
      size_t endq = line.rfind('"');
      if (endq != string::npos && endq > second + 1) {
        string raw = line.substr(second + 2, endq - (second + 2));
        // unescape double quotes
        for (size_t i = 0; i < raw.size(); ++i) {
          if (raw[i] == '"' && i + 1 < raw.size() && raw[i + 1] == '"') { note.push_back('"'); ++i; }
          else note.push_back(raw[i]);
        }
      }
      // after end quote, expect ,tags
      if (endq + 2 < line.size()) {
        tags = line.substr(endq + 2);
      }
    }
    MoodEntry e; e.timestamp = parseIso8601(ts); e.mood = mood; e.note = note; e.tagsCsv = tags; items.push_back(e);
  }
  return items;
}

vector<MoodEntry> FileStorage::readLastDays(int days) const {
  auto all = readAll();
  if (days <= 0) return {};
  auto now = chrono::system_clock::now();
  auto cutoff = now - chrono::hours(24 * days);
  vector<MoodEntry> recent;
  for (const auto& e : all) {
    if (e.timestamp >= cutoff) recent.push_back(e);
  }
  return recent;
}


