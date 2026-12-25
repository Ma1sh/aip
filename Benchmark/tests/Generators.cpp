#include "Generators.h"
#include <algorithm>
#include <numeric>
#include <random>
using namespace std;
vector<int> GenerateIntVector(size_t n, int lo, int hi, unsigned seed) {
  mt19937 g(seed);
  vector<int> a(n);
  uniform_int_distribution<int> d(lo, hi);
  for (auto &x : a)
    x = d(g);
  return a;
}
vector<double> GenerateDoubleVector(size_t n, double lo, double hi,
                                    unsigned seed) {
  mt19937 g(seed);
  vector<double> a(n);
  uniform_real_distribution<double> d(lo, hi);
  for (auto &x : a)
    x = d(g);
  return a;
}
vector<string> GenerateStringVector(size_t n, int lo, int hi, unsigned seed) {
  mt19937 g(seed);
  vector<string> a(n);
  for (auto &s : a) {
    s.resize(uniform_int_distribution<int>(lo, hi)(g));
    for (auto &c : s)
      c = 'a' + g() % 26;
  }
  return a;
}
vector<SPerson> GeneratePeople(size_t n, unsigned seed) {
  auto names = GenerateStringVector(n, 3, 9, seed);
  auto surnames = GenerateStringVector(n, 4, 12, seed + 1);
  auto ages = GenerateIntVector(n, 18, 80, seed + 2);
  auto salaries = GenerateDoubleVector(n, 20000, 200000, seed + 3);
  vector<SPerson> a;
  for (size_t i = 0; i < n; ++i)
    a.push_back({names[i], surnames[i], ages[i], salaries[i]});
  return a;
}
vector<int> Ordered(size_t n, bool reverse) {
  vector<int> a(n);
  iota(a.begin(), a.end(), 0);
  if (reverse)
    std::reverse(a.begin(), a.end());
  return a;
}
vector<int> NearlySorted(size_t n, unsigned seed) {
  auto a = Ordered(n);
  mt19937 g(seed);
  for (size_t i = 0; i < n / 100; ++i) {
    size_t x = g() % n, y = g() % n;
    swap(a[x], a[y]);
  }
  return a;
}
