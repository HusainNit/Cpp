#include "Scoping/print.hpp"
#include <iostream>

consteval int g_age { 22 }; // globae var	[static duration = zero-initialized by default ], can be in user defind namespace and can be constinit as init at compile time and mutable(can be change)
// if we have local value same name as this var here will be shadowing. as the local willbe uwed in it scope of local even thought there local and global same name.
// :: can used to aceess the global


int main() {


	int g_age{ 20 }; // shadwoing 

	// origonal call
		//Scoping::printMsg(); 

	// namespace allises
	namespace scopeEx = Scoping;   // namespace scopeEx = Scoping::Nscoping;
	scopeEx::printMsg();

	std::cout << g_age;


	return 0;
}
