#include <iostream>
#include <string>
#include <vector>
#include <optional>
#include <cstdlib>
#include "MoodEntry.hpp"
#include "FileStorage.hpp"
#include "AffirmationEngine.hpp"
#include "Summary.hpp"

using std::cout; using std::cerr; using std::endl; using std::string; using std::vector;

static void printUsage() {
  cout << "MoodMate CLI\n";
  cout << "Commands:\n";
  cout << "  log <mood> [note...] [--tags t1,t2] - Log mood with optional note and tags\n";
  cout << "  affirm <mood> [note...] - Generate an affirmation for a mood (no save)\n";
  cout << "  week [--tag t]          - Show last 7 days summary (optional tag filter)\n";
  cout << "  moods                   - List supported mood keywords\n";
  cout << "\nOptions:\n";
  cout << "  --data-dir PATH         - Override data directory (or set MOODMATE_DATA_DIR)\n";
  cout << "  help                    - Show this help\n";
}

int main(int argc, char** argv) {
  try {
    // Resolve data directory (flag > env > default)
    std::string dataDirFlag;
    for (int i = 1; i < argc; ++i) {
      if (string(argv[i]) == "--data-dir" && i + 1 < argc) { dataDirFlag = argv[i+1]; break; }
    }
    const char* envDir = std::getenv("MOODMATE_DATA_DIR");
    // Default to local repo folder ./data
    std::string dataDir = !dataDirFlag.empty() ? dataDirFlag
                         : (envDir ? string(envDir)
                                   : string("./data"));
    FileStorage storage(dataDir);
    AffirmationEngine affirm;

    if (argc <= 1) {
      printUsage();
      return 0;
    }

    string cmd = argv[1];
    if (cmd == "help" || cmd == "-h" || cmd == "--help") {
      printUsage();
      return 0;
    }

    if (cmd == "log") {
      if (argc < 3) {
        cerr << "Error: mood is required.\n";
        return 1;
      }
      string mood = argv[2];
      string note;
      string tags;
      for (int i = 3; i < argc; ++i) {
        string arg = argv[i];
        if (arg == "--tags" && i + 1 < argc) { tags = argv[++i]; continue; }
        if (!note.empty()) note += " ";
        note += arg;
      }
      MoodEntry entry = MoodEntry::forToday(mood, note);
      entry.tagsCsv = tags;
      storage.append(entry);
      cout << "Saved mood: " << mood
           << (note.empty() ? "" : " | note: ") << note
           << (tags.empty() ? "" : " | tags: ") << tags << "\n";
      cout << "Affirmation: " << affirm.generate(mood, note) << "\n";
      return 0;
    }

    if (cmd == "affirm") {
      if (argc < 3) {
        cerr << "Error: mood is required.\n";
        return 1;
      }
      string mood = argv[2];
      string note;
      for (int i = 3; i < argc; ++i) {
        if (!note.empty()) note += " ";
        note += argv[i];
      }
      cout << affirm.generate(mood, note) << "\n";
      return 0;
    }

    if (cmd == "moods") {
      auto list = affirm.supportedMoods();
      cout << "Supported moods (aliases normalized):\n";
      for (const auto& m : list) cout << "  - " << m << "\n";
      return 0;
    }

    if (cmd == "week") {
      string tagFilter;
      for (int i = 2; i < argc; ++i) {
        string arg = argv[i];
        if (arg == "--tag" && i + 1 < argc) { tagFilter = argv[++i]; }
      }
      vector<MoodEntry> last7 = storage.readLastDays(7);
      if (!tagFilter.empty()) {
        vector<MoodEntry> filtered;
        for (const auto& e : last7) {
          if (e.tagsCsv.find(tagFilter) != string::npos) filtered.push_back(e);
        }
        last7.swap(filtered);
      }
      WeeklySummary summary = summarizeWeek(last7);
      cout << renderWeeklySummary(summary) << endl;
      return 0;
    }

    cerr << "Unknown command: " << cmd << "\n";
    printUsage();
    return 1;
  } catch (const std::exception& ex) {
    std::cerr << "Fatal error: " << ex.what() << std::endl;
    return 2;
  }
}


