#include "Greeter.h"
#include <iostream>
int main(int argc, char **argv) {
  std::cout << NGreeter::Greet(argc > 1 ? argv[1] : "World") << std::endl;
}
