#include "Generators.h"
#include "Sorting.h"
#include "Timer.h"
#include <iostream>
using namespace std;
using namespace NBenchmark;
int main(int argc, char **argv) try {
  string algo;
  int n = -1, r = 0;
  for (int i = 1; i < argc; i += 2) {
    if (i + 1 >= argc)
      return 1;
    string k = argv[i], v = argv[i + 1];
    if (k == "--algo")
      algo = v;
    else if (v.find_first_not_of("0123456789") != string::npos)
      return 1;
    else if (k == "--size")
      n = stoi(v);
    else if (k == "--repeats")
      r = stoi(v);
    else
      return 1;
  }
  if (n < 0 || r <= 0 || (algo != "bubble" && algo != "std"))
    throw invalid_argument(
        "Usage: Benchmark --algo bubble|std --size N --repeats R");
  auto data = GenerateIntVector(n, 0, 1000000);
  vector<int> a;
  auto check = [&] {
    if (!is_sorted(a.begin(), a.end()))
      throw runtime_error("sort");
  };
  auto s = Measure(
      [&] {
        check();
        a = data;
      },
      [&] {
        if (algo == "bubble")
          BubbleSortClassic(a);
        else
          StdSort(a);
      },
      r);
  check();
  cout << "us: min=" << s.min << " max=" << s.max << " mean=" << s.mean
       << " median=" << s.median << endl;
} catch (const exception &e) {
  cerr << e.what() << endl;
  return 1;
}
