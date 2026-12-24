#include "PmergeMe.hpp"
#include <exception>
#include <algorithm>
#include <iostream>
#include <ctime>
#include <iomanip>

int main(int argc, char * argv[]) {
	if (argc == 1) {
		std::cerr << "Empty input!" << std::endl;
		return 1;
	}

	PmergeMe	PMe;

	try {
		const std::clock_t	vect_parse_start = std::clock();
		std::vector<Elem>	vect_input = PMe.vectParseInput(argv);
		const std::clock_t	vect_parse_end = std::clock();

		const std::clock_t	list_parse_start = std::clock();
		std::list<Elem>		list_input = PMe.listParseInput(argv);
		const std::clock_t	list_parse_end = std::clock();
		
		PMe.seqGenerator();

		std::cout << "Before: ";
		for (size_t k = 0; k < vect_input.size(); k++) {
			std::cout << vect_input[k].value;
			if (k < vect_input.size() - 1)
				std::cout << " ";
		}
		std::cout << std::endl;
		const std::clock_t	vect_sort_start = std::clock();
		std::vector<Elem>	vect_output = PMe.vectPairSortInsert(vect_input);
		const std::clock_t	vect_sort_end = std::clock();
		const std::clock_t	list_sort_start = std::clock();
		std::list<Elem>		list_output = PMe.listPairSortInsert(list_input);
		const std::clock_t	list_sort_end = std::clock();
		std::cout << "After: ";
		for (size_t i = 0; i < vect_output.size(); i++) {
			std::cout << vect_output[i].value;
				if (i < vect_output.size() - 1)
					std::cout << " ";
		}
		std::cout << std::endl;
		std::cout << std::fixed << std::setprecision(0)
		<< "Time to process a range of " << argc - 1 << " elements with std::vector: "
		<< 1000000.0 * (vect_parse_end - vect_parse_start + vect_sort_end - vect_sort_start)
		 / CLOCKS_PER_SEC << " µs\n";
		std::cout << std::fixed << std::setprecision(0)
		<< "Time to process a range of " << argc - 1 << " elements with std::list:   "
		<< 1000000.0 * (list_parse_end - list_parse_start + list_sort_end - list_sort_start)
		 / CLOCKS_PER_SEC << " µs\n";
	}
	catch (std::exception & e) {
		std::cerr << e.what() << std::endl;
		return 1;
	}

	return 0;
}