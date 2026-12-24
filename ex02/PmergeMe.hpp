#ifndef PMERGE_HPP
#define PMERGE_HPP

#include <vector>
#include <list>
#include <cstddef>

struct Elem { int value; size_t id; };
struct Pair { Elem big; Elem small; };

class PmergeMe {
	private:
		std::vector<size_t>	vect_js_seq_;
		std::list<size_t>	list_js_seq_;
		size_t				max_id_;

	public:
		PmergeMe();
		PmergeMe(PmergeMe const & src);
		PmergeMe & operator =(PmergeMe const & rhs);
		~PmergeMe();

		std::vector<Elem>	vectParseInput(char ** argv);
		std::list<Elem>		listParseInput(char ** argv);
		std::vector<Elem>	vectPairSortInsert(std::vector<Elem> prev_winners);
		std::list<Elem>		listPairSortInsert(std::list<Elem> prev_winners);
		void				seqGenerator();
		static bool			lessByValue(Elem const & a, Elem const & b);
	};

#endif