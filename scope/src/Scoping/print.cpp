#include "scoping/print.hpp"

#include <iostream>

void print() {
  std::cout << "gloable function\n";
}

namespace { // local link

void isstring() {
  // validation, dont know :(
}

} // namespace

namespace scoping {

// nested namespace
namespace nested_scope {
void print() {
  std::cout << "nested print\n";
}
} // namespace nested_scope

void print() {
  std::cout << "print namespace test\n";
}

void printMsg() {
  print();
  ::print(); // will call the one otuside the namspace or globle func
  nested_scope::print();
}
} // namespace scoping

// nested can be defined as Scoping::Nscoping { };   -> this is just style choise