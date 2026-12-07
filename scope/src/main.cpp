#include "scoping/print.hpp"

#include <iostream>

constexpr int g_age{22};
// global var	[static duration = zero-initialized by default ], can be in user defind
// namespace and can be constinit as init at compile time and mutable(can be change)
// if we have local value same name as this var here will be shadowing. as the local willbe uwed in
// it scope of local even thought there local and global same name.
// :: can used to aceess the global
// best approach is Unnamed Namespace insted of static

int main() {
  // int g_age{ 20 }; // shadwoing   **gives -Werror=shadow **

  // origonal call
  // scoping::printMsg();

  // namespace allises
  namespace scopeEx = scoping; // namespace scopeEx = Scoping::nested_scope;
  scopeEx::printMsg();

  // std::cout << g_age;

  return 0;
}
