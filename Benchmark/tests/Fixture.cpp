#include "Fixture.h"
#include <iomanip>
#include <iostream>
using namespace std;
CFixture::CFixture(int argc, char **argv) {
  for (int i = 1; i < argc; i += 2) {
    if (i + 1 == argc)
      throw invalid_argument("Missing value");
    string key = argv[i], v = argv[i + 1];
    if (key == "--filter")
      filter = v;
    else if (key == "--repeats" &&
             v.find_first_not_of("0123456789") == string::npos &&
             (repeats = stoi(v)) > 0)
      continue;
    else if (key == "--output") {
      csv.exceptions(ios::failbit | ios::badbit);
      csv.open(v);
      csv << "test,algorithm,size,min,max,mean,median\n" << setprecision(12);
    } else
      throw invalid_argument(key);
  }
}
void CFixture::AddTest(CTestCase t) { tests.push_back(t); }
int CFixture::Run() {
  int passed = 0, failed = 0;
  cout << left << setw(22) << "test" << setw(26) << "algorithm" << right
       << setw(10) << "size" << setw(14) << "min(us)" << setw(14) << "max"
       << setw(14) << "mean" << setw(14) << "median" << fixed << setprecision(3)
       << '\n';
  for (auto &t : tests) {
    current = t.name;
    if (current.find(filter) == string::npos)
      continue;
    try {
      if (t.run())
        throw runtime_error("verification");
      ++passed;
    } catch (const exception &e) {
      cerr << "[FAIL] " << current << " " << e.what() << '\n';
      ++failed;
    }
  }
  cout << passed << " passed, " << failed << " failed\n";
  return failed || !passed ? 1 : 0;
}
void CFixture::Time(string algo, size_t n, function<void()> prepare,
                    function<void()> action, function<bool()> valid) {
  // Проверяем предыдущий результат перед подготовкой следующего повтора.
  bool first = true;
  auto check = [&] {
    if (!valid())
      throw runtime_error(algo);
  };
  auto s = NBenchmark::Measure(
      [&] {
        if (!first)
          check();
        first = false;
        prepare();
      },
      action, repeats);
  check();
  cout << left << setw(22) << current << setw(26) << algo << right << setw(10)
       << n << setw(14) << s.min << setw(14) << s.max << setw(14) << s.mean
       << setw(14) << s.median << endl;
  if (csv.is_open())
    csv << current << ',' << algo << ',' << n << ',' << s.min << ',' << s.max
        << ',' << s.mean << ',' << s.median << endl;
}
