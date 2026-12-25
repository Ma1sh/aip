#pragma once
#include "Timer.h"
#include <fstream>
#include <stdexcept>
#include <vector>
struct CTestCase {
  std::string name;
  std::function<int()> run;
};
class CFixture {
  std::vector<CTestCase> tests;
  std::ofstream csv;
  std::string filter, current;
  int repeats = 3;

public:
  CFixture(int argc, char **argv);
  void AddTest(CTestCase t);
  int Run();
  void Time(std::string algorithm, size_t size, std::function<void()> prepare,
            std::function<void()> action, std::function<bool()> valid);
};
void Containers(CFixture &f, int n);
void Searches(CFixture &f, int n);
