#include "BitcoinExchange.hpp"
#include <iostream>
#include <iomanip>

int main (int argc, char ** argv) {
	if (argc != 2) {
		std::cerr << "Error: could not open file" << std::endl;
		return 1;
	}

	Btc btc;
	std::cout << std::setprecision(10);

	try {
		btc.parseExchange("data.csv");
	}
	catch (std::exception & e) {
		std::cerr << e.what() << std::endl;
		return 1;
	}

	try {
		btc.calculateSum(argv[1]);
	}
	catch (std::exception & e) {
		std::cerr << e.what() << std::endl;
		return 1;
	}
	
	return 0;
}