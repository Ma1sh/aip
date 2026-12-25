#pragma once
#include <functional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
class CFixture {
  std::vector<std::pair<std::string, std::function<void()>>> tests;

public:
  void AddTest(std::string name, std::function<void()> test);
  int Run(const std::string &filter);
};
void AssertTrue(bool condition, const std::string &message);
void AssertEqual(double expected, double actual, double eps = 1e-9);
template <class TException> void AssertThrows(std::function<void()> f) {
  try {
    f();
  } catch (const TException &) {
    return;
  } catch (...) {
    throw std::runtime_error("Wrong exception type");
  }
  throw std::runtime_error("Expected exception was not thrown");
}
