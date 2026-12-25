#include "Fixture.h"
#include "Generators.h"
#include <algorithm>
#include <deque>
#include <iostream>
#include <list>
#include <numeric>
#include <random>
#include <set>
#include <type_traits>
#include <unordered_set>
using namespace std;
template <class C> void Operations(CFixture &f, int n, string label) {
  C a;
  auto clear = [&] { C().swap(a); };
  auto fill = [&] {
    a.assign(n, 0);
    iota(a.begin(), a.end(), 0);
  };
  auto full = [&] { return int(a.size()) == n; };
  f.Time(
      label + ".back", n, clear,
      [&] {
        for (int i = 0; i < n; ++i)
          a.push_back(i);
      },
      full);
  f.Time(
      label + ".front", n, clear,
      [&] {
        for (int i = 0; i < n; ++i)
          a.insert(a.begin(), i);
      },
      full);
  f.Time(
      label + ".middle", n, clear,
      [&] {
        for (int i = 0; i < n; ++i)
          a.insert(next(a.begin(), i / 2), i);
      },
      full);
  long long sum = 0;
  f.Time(
      label + ".sum", n, fill,
      [&] { sum = accumulate(a.begin(), a.end(), 0LL); },
      [&] { return sum == 1LL * n * (n - 1) / 2; });
  auto even = [](int x) { return x % 2 == 0; };
  f.Time(
      label + ".erase", n, fill,
      [&] {
        if constexpr (is_same_v<C, list<int>>)
          a.remove_if(even);
        else
          a.erase(remove_if(a.begin(), a.end(), even), a.end());
      },
      [&] {
        return int(a.size()) == n / 2 && none_of(a.begin(), a.end(), even);
      });
}
void Containers(CFixture &f, int n) {
  Operations<vector<int>>(f, n, "vector");
  Operations<list<int>>(f, n, "list");
  Operations<deque<int>>(f, n, "deque");
  vector<int> a;
  f.Time(
      "vector.reserve_back", n,
      [&] {
        vector<int>().swap(a);
        a.reserve(n);
      },
      [&] {
        for (int i = 0; i < n; ++i)
          a.push_back(i);
      },
      [&] { return int(a.size()) == n; });
  for (bool reserveFirst : {false, true}) {
    vector<int> v;
    if (reserveFirst)
      v.reserve(n);
    int changes = 0;
    for (int i = 0; i < n; ++i) {
      auto old = v.capacity();
      v.push_back(i);
      changes += v.capacity() != old;
    }
    cout << "capacity " << n << " " << reserveFirst << " " << changes << endl;
  }
}
void Searches(CFixture &f, int n) {
  auto data = Ordered(n);
  mt19937 gen(42);
  shuffle(data.begin(), data.end(), gen);
  auto queries = GenerateIntVector(10000, 0, 2 * n - 1);
  int expected =
      count_if(queries.begin(), queries.end(), [=](int x) { return x < n; });
  auto run = [&](auto a, string name, auto build, auto contains) {
    using C = decltype(a);
    f.Time(
        name + ".build", n, [&] { C().swap(a); }, [&] { build(a); },
        [&] {
          return int(a.size()) == n &&
                 (name != "binary" || is_sorted(a.begin(), a.end()));
        });
    int hits = 0;
    f.Time(
        name + ".lookup", n, [&] { hits = 0; },
        [&] {
          for (int x : queries)
            hits += contains(a, x);
        },
        [&] { return hits == expected; });
  };
  run(
      vector<int>{}, "find", [&](auto &a) { a = data; },
      [](auto &a, int x) { return find(a.begin(), a.end(), x) != a.end(); });
  run(
      vector<int>{}, "binary",
      [&](auto &a) {
        a = data;
        sort(a.begin(), a.end());
      },
      [](auto &a, int x) { return binary_search(a.begin(), a.end(), x); });
  auto fill = [&](auto &a) { a.insert(data.begin(), data.end()); };
  auto contains = [](auto &a, int x) { return a.count(x); };
  run(set<int>{}, "set", fill, contains);
  run(unordered_set<int>{}, "unordered_set", fill, contains);
}
