#pragma once
#include <string>
#include <vector>
struct SPerson {
  std::string name, surname;
  int age;
  double salary;
};
std::vector<int> GenerateIntVector(size_t n, int lo, int hi,
                                   unsigned seed = 42);
std::vector<double> GenerateDoubleVector(size_t n, double lo, double hi,
                                         unsigned seed = 42);
std::vector<std::string> GenerateStringVector(size_t n, int lo, int hi,
                                              unsigned seed = 42);
std::vector<SPerson> GeneratePeople(size_t n, unsigned seed = 42);
std::vector<int> Ordered(size_t n, bool reverse = false);
std::vector<int> NearlySorted(size_t n, unsigned seed = 42);
