#include "Greeter.h"
#include "Version.h"
#include <climits>
#include <iostream>
int main(int argc, char **argv) {
  using namespace std;
  cout << "EnvironmentTest OK\nVersion " << PROJECT_VERSION << '\n';
#if defined(__clang__)
  cout << "Clang " << __clang_version__;
#elif defined(_MSC_VER)
  cout << "MSVC " << _MSC_VER;
#elif defined(__GNUC__)
  cout << "GCC " << __VERSION__;
#else
  cout << "Unknown compiler";
#endif
  cout << ", __cplusplus=" << __cplusplus << ", " << sizeof(void *) * CHAR_BIT
       << " bits, ";
#ifdef NDEBUG
  cout << "Release\n";
#else
  cout << "Debug\n";
#endif
#ifdef ENABLE_VERBOSE
  cout << "Executable: " << argv[0] << "\n";
#endif
  cout << "Arguments: " << argc - 1 << '\n';
  for (int i = 1; i < argc; ++i)
    cout << i << ": " << argv[i] << '\n';
  if (argc == 1)
    cout << NGreeter::Greet("C++") << '\n';
  for (int i = 1; i < argc; ++i) {
    string a = argv[i];
    if (a == "--help")
      cout << "Usage: EnvironmentTest [--name NAME] [--help]\n";
    else if (a == "--name" && i + 1 < argc &&
             string(argv[i + 1]).find("--") != 0)
      cout << NGreeter::Greet(argv[++i]) << '\n';
    else {
      cerr << "Invalid or incomplete option: " << a << '\n';
      return 1;
    }
  }
}
