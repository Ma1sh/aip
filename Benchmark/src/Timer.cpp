#include "Timer.h"
#include <algorithm>
#include <iostream>
#include <numeric>
#include <stdexcept>
#include <vector>
namespace NBenchmark {
CTimer::CTimer(const std::string &label) : label(label), start(Clock::now()) {}
CTimer::~CTimer() {
  auto elapsed = Clock::now() - start;
  std::cout << label << ": "
            << std::chrono::duration<double, std::micro>(elapsed).count()
            << " microseconds\n";
}
SStats Measure(const std::function<void()> &prepare,
               const std::function<void()> &action, int repeats) {
  if (repeats < 1)
    throw std::invalid_argument("Positive repeats required");
  std::vector<double> t;
  prepare();
  action();
  for (int i = 0; i < repeats; ++i) {
    prepare();
    auto start = Clock::now();
    action();
    auto elapsed = Clock::now() - start;
    t.push_back(std::chrono::duration<double, std::micro>(elapsed).count());
  }
  std::sort(t.begin(), t.end());
  return {t.front(), t.back(),
          std::accumulate(t.begin(), t.end(), 0.0) / repeats,
          (t[repeats / 2] + t[(repeats - 1) / 2]) / 2};
}
} // namespace NBenchmark
