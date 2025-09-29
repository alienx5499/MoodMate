#pragma once

#include <string>
#include <vector>

class AffirmationEngine {
public:
  std::string generate(const std::string& mood, const std::string& note) const;
  std::vector<std::string> supportedMoods() const;
  std::string normalize(const std::string& mood) const;
  std::string suggestClosest(const std::string& mood) const;
};


