#pragma once
#include <chrono>
#include <functional>
#include <string>
namespace NBenchmark {
using Clock = std::chrono::steady_clock;
class CTimer {
  std::string label;
  Clock::time_point start;

public:
  explicit CTimer(const std::string &label);
  ~CTimer();
};
struct SStats {
  double min, max, mean, median;
};
SStats Measure(const std::function<void()> &prepare,
               const std::function<void()> &action, int repeats);
} // namespace NBenchmark
