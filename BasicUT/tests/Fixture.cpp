#include "Fixture.h"
#include <chrono>
#include <cmath>
#include <iostream>
using namespace std;
using Clock = chrono::steady_clock;
void AssertTrue(bool c, const string &msg) {
  if (!c)
    throw runtime_error(msg);
}
void AssertEqual(double e, double a, double eps) {
  AssertTrue(abs(e - a) <= eps,
             "Expected " + to_string(e) + ", got " + to_string(a));
}
void CFixture::AddTest(string name, function<void()> t) {
  tests.emplace_back(name, t);
}
double elapsed(Clock::time_point start) {
  return chrono::duration<double, micro>(Clock::now() - start).count();
}
int CFixture::Run(const string &filter) {
  auto begin = Clock::now();
  int pass = 0, fail = 0;
  for (auto &[name, test] : tests) {
    if (name.find(filter) == string::npos)
      continue;
    auto start = Clock::now();
    try {
      test();
      ++pass;
      cout << "[PASS] ";
    } catch (const exception &e) {
      ++fail;
      cout << "[FAIL] " << e.what() << " ";
    } catch (...) {
      ++fail;
      cout << "[FAIL] unknown exception ";
    }
    cout << name << " " << elapsed(start) << " us\n";
  }
  cout << pass << " passed, " << fail << " failed, " << elapsed(begin)
       << " us total\n";
  return fail || !pass ? 1 : 0;
}
