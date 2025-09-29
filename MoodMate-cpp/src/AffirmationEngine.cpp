#include "AffirmationEngine.hpp"
#include <algorithm>
#include <cctype>
#include <vector>

using namespace std;

static string toLower(string s) {
  transform(s.begin(), s.end(), s.begin(), [](unsigned char c){ return std::tolower(c); });
  return s;
}

string AffirmationEngine::generate(const string& moodIn, const string& noteIn) const {
  string mood = normalize(moodIn);
  string note = toLower(noteIn);

  auto contains = [&](const string& key){ return note.find(key) != string::npos; };

  if (mood == "happy" || mood == "joyful" || mood == "grateful") {
    return "Savor this moment. You earned this joy, and it’s safe to feel it.";
  }
  if (mood == "sad" || mood == "down" || mood == "low") {
    if (contains("alone") || contains("lonely"))
      return "You’re not alone. Your feelings matter, and connection is coming.";
    return "It’s okay to feel sad. You’re allowed to rest and be gentle with yourself.";
  }
  if (mood == "anxious" || mood == "nervous" || mood == "stressed") {
    if (contains("deadline") || contains("exam") || contains("interview"))
      return "Breathe. You’ve handled challenges before—one step at a time is enough.";
    return "Your mind is seeking safety. Slow down; your pace today is enough.";
  }
  if (mood == "angry" || mood == "frustrated") {
    return "Your boundary was crossed. Honor it. You can respond with clarity later.";
  }
  if (mood == "tired" || mood == "exhausted" || mood == "burnt" || mood == "burned out") {
    return "Rest is productive. Your worth isn’t measured by output today.";
  }
  if (mood == "motivated" || mood == "focused" || mood == "energized") {
    return "Momentum is here—channel it into one meaningful action now.";
  }
  if (mood == "confused" || mood == "lost") {
    return "Uncertainty is part of growth. You don’t need the full map to take the next step.";
  }
  if (mood == "grateful" || contains("grateful") || contains("gratitude")) {
    return "Gratitude strengthens you. Let it anchor you through the week.";
  }

  // Default supportive message with suggestion if mood seems unknown
  string hint = suggestClosest(moodIn);
  if (!hint.empty())
    return "I see you. Whatever today brings, you are worthy and capable. (Did you mean '" + hint + "'?)";
  return "I see you. Whatever today brings, you are worthy and capable.";
}

vector<string> AffirmationEngine::supportedMoods() const {
  return {
    "happy","joyful","grateful","sad","down","low","anxious","nervous","stressed",
    "angry","frustrated","tired","exhausted","burnt","burned out","motivated","focused","energized",
    "confused","lost"
  };
}

string AffirmationEngine::normalize(const string& mood) const {
  string m = toLower(mood);
  if (m == "joy" ) return "happy";
  if (m == "joyful") return "happy";
  if (m == "grateful" || m == "gratitude") return "grateful";
  if (m == "depressed" ) return "sad";
  if (m == "anxiety") return "anxious";
  if (m == "burnout" || m == "burned" || m == "burned-out") return "burnt";
  return m;
}

static int levenshtein(const string& a, const string& b) {
  const int n = (int)a.size(), m = (int)b.size();
  vector<int> prev(m + 1), cur(m + 1);
  for (int j = 0; j <= m; ++j) prev[j] = j;
  for (int i = 1; i <= n; ++i) {
    cur[0] = i;
    for (int j = 1; j <= m; ++j) {
      int cost = (a[i-1] == b[j-1]) ? 0 : 1;
      cur[j] = std::min({ prev[j] + 1, cur[j-1] + 1, prev[j-1] + cost });
    }
    prev.swap(cur);
  }
  return prev[m];
}

string AffirmationEngine::suggestClosest(const string& mood) const {
  string m = toLower(mood);
  auto list = supportedMoods();
  int bestDist = 1e9; string best;
  for (const auto& s : list) {
    int d = levenshtein(m, s);
    if (d < bestDist) { bestDist = d; best = s; }
  }
  if (bestDist <= 2) return best; // reasonable guess
  return "";
}


