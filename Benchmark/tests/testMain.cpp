#include "Fixture.h"
#include "Generators.h"
#include "Sorting.h"
#include <iostream>
#include <numeric>
#include <tuple>
using namespace std;
using namespace NBenchmark;
const vector<string> names = {"BubbleSortClassic", "BubbleSortOptimized",
                              "InsertionSort",     "SelectionSort",
                              "std::sort",         "MergeSort",
                              "QuickSort",         "QuickSortMedian",
                              "HeapSort",          "std::stable_sort"};
template <class T> void Sort(vector<T> &a, int id) {
  switch (id) {
  case 0:
    BubbleSortClassic(a);
    break;
  case 1:
    BubbleSortOptimized(a);
    break;
  case 2:
    InsertionSort(a);
    break;
  case 3:
    SelectionSort(a);
    break;
  case 4:
    StdSort(a);
    break;
  case 5:
    MergeSort(a);
    break;
  case 6:
    QuickSort(a);
    break;
  case 7:
    QuickSortMedian(a);
    break;
  case 8:
    HeapSort(a);
    break;
  case 9:
    stable_sort(a.begin(), a.end());
    break;
  }
}
struct Counted {
  int value;
  inline static long long comparisons = 0, swaps = 0;
  Counted(int x) : value(x) {}
  friend bool operator<(Counted x, Counted y) {
    ++comparisons;
    return x.value < y.value;
  }
  friend void swap(Counted &a, Counted &b) {
    ++swaps;
    std::swap(a.value, b.value);
  }
};
template <class T>
int CompareSorts(CFixture &f, const vector<T> &data, int first, int last,
                 bool count = false) {
  auto ref = data;
  sort(ref.begin(), ref.end());
  if (!is_sorted(ref.begin(), ref.end()))
    return 1;
  for (int i = first; i <= last; ++i) {
    vector<T> a;
    f.Time(
        names[i], data.size(), [&] { a = data; }, [&] { Sort(a, i); },
        [&] { return is_sorted(a.begin(), a.end()) && a == ref; });
    if constexpr (is_same_v<T, int>) {
      if (count) {
        vector<Counted> b(data.begin(), data.end());
        Counted::comparisons = Counted::swaps = 0;
        Sort(b, i);
        cout << "operations " << data.size() << " " << names[i] << " "
             << Counted::comparisons << " " << Counted::swaps << endl;
        if (!is_sorted(b.begin(), b.end()))
          return 1;
      }
    }
  }
  return 0;
}
int SortIntVector(CFixture &f, size_t n, int lo, int hi) {
  auto data = GenerateIntVector(n, lo, hi);
  for (int id : {0, 4}) {
    auto a = data;
    {
      CTimer timer(names[id]);
      Sort(a, id);
    }
    if (!is_sorted(a.begin(), a.end()))
      return 1;
  }
  return CompareSorts(f, data, 0, 9);
}
template <class T, class C>
void Custom(CFixture &f, string name, const vector<T> &data, C less) {
  vector<T> a;
  f.Time(
      name, data.size(), [&] { a = data; }, [&] { StdSort(a, less); },
      [&] { return is_sorted(a.begin(), a.end(), less); });
}
int People(CFixture &f) {
  auto a = GeneratePeople(100000);
  Custom(f, "age", a, [](auto &x, auto &y) { return x.age < y.age; });
  Custom(f, "surname_name", a, [](auto &x, auto &y) {
    return tie(x.surname, x.name) < tie(y.surname, y.name);
  });
  Custom(f, "salary_desc", a,
         [](auto &x, auto &y) { return x.salary > y.salary; });
  vector<SPerson *> p;
  for (auto &x : a)
    p.push_back(&x);
  vector<size_t> idx(a.size());
  iota(idx.begin(), idx.end(), 0);
  Custom(f, "age_pointer", p, [](auto x, auto y) { return x->age < y->age; });
  Custom(f, "age_index", idx,
         [&](size_t x, size_t y) { return a[x].age < a[y].age; });
  for (bool large : {false, true}) {
    auto strings =
        GenerateStringVector(a.size(), large ? 100 : 1, large ? 200 : 8);
    string label = large ? "long" : "short";
    Custom(f, label, strings, less<string>{});
    for (auto &s : strings)
      s = "prefix_prefix_prefix_" + s;
    Custom(f, label + "_prefix", strings, less<string>{});
  }
  return 0;
}
int main(int argc, char **argv) try {
  CFixture f(argc, argv);
  f.AddTest({"Edges", [&] {
               for (auto a : vector<vector<int>>{
                        {}, {1}, {2, 1}, {1, 2}, {3, 3}, {2, 1, 2, 0}})
                 if (CompareSorts(f, a, 0, 9))
                   return 1;
               return 0;
             }});
  f.AddTest({"Int", [&] {
               return SortIntVector(f, 1000, 0, 1000) ||
                      SortIntVector(f, 5000, 0, 1000) ||
                      SortIntVector(f, 100, 10000000, 100000000);
             }});
  f.AddTest({"Strings", [&] {
               return CompareSorts(f, GenerateStringVector(100, 1, 10), 0, 9);
             }});
  f.AddTest({"Double", [&] {
               return CompareSorts(f, GenerateDoubleVector(100, -10, 10), 0, 9);
             }});
  for (string kind : {"random", "sorted", "reverse", "nearly"})
    f.AddTest({"V1_" + kind, [&, kind] {
                 for (int n : {1000, 2000, 4000, 8000}) {
                   auto a = kind == "random" ? GenerateIntVector(n, 0, 10000000)
                            : kind == "nearly" ? NearlySorted(n)
                                               : Ordered(n, kind == "reverse");
                   if (CompareSorts(f, a, 0, 4, true))
                     return 1;
                 }
                 return 0;
               }});
  f.AddTest({"V2_random", [&] {
               for (int n : {10000, 20000, 40000, 80000, 100000, 1000000})
                 if (CompareSorts(f, GenerateIntVector(n, 0, 10000000), 4, 9))
                   return 1;
               return 0;
             }});
  f.AddTest({"V2_sorted", [&] {
               for (int n : {10000, 100000})
                 if (CompareSorts(f, Ordered(n), 6, 7))
                   return 1;
               return 0;
             }});
  f.AddTest({"V2_equal", [&] {
               return CompareSorts(f, GenerateIntVector(10000, 7, 7), 0, 9);
             }});
  f.AddTest({"V3_people_strings", [&] { return People(f); }});
  f.AddTest({"V4_containers", [&] {
               for (int n : {1000, 10000, 100000})
                 Containers(f, n);
               return 0;
             }});
  f.AddTest({"V4_search", [&] {
               for (int n : {1000, 10000, 100000})
                 Searches(f, n);
               return 0;
             }});
  f.AddTest({"V5_graph", [&] {
               for (int n = 1000; n <= 16000; n *= 2) {
                 auto a = GenerateIntVector(n, 0, 10000000);
                 if (CompareSorts(f, a, 0, 0) || CompareSorts(f, a, 4, 4))
                   return 1;
               }
               return 0;
             }});
  return f.Run();
} catch (const exception &e) {
  cerr << e.what() << endl;
  return 1;
}
