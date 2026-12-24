#include "RPN.hpp"
#include <iostream>
#include <string>
#include <exception>
#include <iomanip>

int main(int argc, char * argv[]) {
	if (argc != 2) {
		std::cerr << "Error: Pass exactly one string" << std::endl;
		return 1;
	}

	Rpn	rpn;
	std::cout << std::setprecision(10);

	try {
		rpn.calculateSum(argv[1]);
	}
	catch (std::exception & e) {
		std::cerr << e.what() << std::endl;
		return 1;
	}

	return 0;
}