#include "PmergeMe.hpp"
#include <iostream>
#include <sstream>
#include <algorithm>
#include <stdexcept>
#include <string>

	PmergeMe::PmergeMe() { max_id_ = 0; }
	PmergeMe::PmergeMe(PmergeMe const & src) {
		this->vect_js_seq_ = src.vect_js_seq_;
		this->list_js_seq_ = src.list_js_seq_;
		this->max_id_ = src.max_id_;
	};
	PmergeMe & PmergeMe::operator =(PmergeMe const & rhs) {
		if (this != &rhs) {
			this->vect_js_seq_ = rhs.vect_js_seq_;
			this->list_js_seq_ = rhs.list_js_seq_;
			this->max_id_ = rhs.max_id_;
		}
		return *this;
	};
	PmergeMe::~PmergeMe() {};

	bool	PmergeMe::lessByValue(Elem const & a, Elem const & b) {
		return a.value < b.value;
	};

	std::vector<Elem>	PmergeMe::vectParseInput(char ** argv) {
		std::vector<int> ret;
		for (size_t i = 1; argv[i]; i++) {
			std::string	str(argv[i]);
			if (str.empty())
				throw std::runtime_error("Empty input sequence!");
			if (str.find(' '	) != std::string::npos)
				throw std::runtime_error("Enter input without quotes!");
			std::istringstream is(argv[i]);
			int num;
			is >> num;
			if (is.fail()) {
				throw std::runtime_error("Illegal characters in input sequence!");
			}
			if (!is.eof()) {
				throw std::runtime_error("Illegal characters in input sequence!");
			}
			if (num < 0) {
				throw std::runtime_error("Negative numbers in input sequence!");
			}
			ret.push_back(num);

		}
		std::vector<Elem> input;
		for (size_t i = 0; i < ret.size(); i++) {
			Elem elem = { ret[i], i };
			input.push_back(elem);
			this->max_id_ = i + 1;
		};
		return input;
	}

	std::list<Elem>	PmergeMe::listParseInput(char ** argv) {
		std::list<int> ret;
		for (size_t i = 1; argv[i]; i++) {
			std::string	str(argv[i]);
			if (str.empty())
				throw std::runtime_error("Empty input sequence!");
			if (str.find(' ') != std::string::npos)
				throw std::runtime_error("Enter input without quotes!");
			std::istringstream is(argv[i]);
			int num;
			is >> num;
			if (is.fail()) {
				throw std::runtime_error("Illegal characters in input sequence!");
			}
			if (!is.eof()) {
				throw std::runtime_error("Illegal characters in input sequence!");
			}
			if (num < 0) {
				throw std::runtime_error("Negative numbers in input sequence!");
			}
			ret.push_back(num);

		}
		std::list<int>::iterator It = ret.begin();
		std::list<Elem> input;
		for (size_t i = 0; i < ret.size(); i++) {
			Elem elem = { *It, i };
			input.push_back(elem);
			this->max_id_ = i + 1;
			++It;
		};
		return input;
	}

	void	PmergeMe::seqGenerator() {
			this->vect_js_seq_.push_back(1);
			this->list_js_seq_.push_back(1);
			size_t x_prev = 1;
			size_t x_prev_prev = 1;
			size_t x = 1;
			for (size_t i = 0; x < this->max_id_ / 2 + 1; i++) {
				x = x_prev_prev * 2 + x_prev;
				this->vect_js_seq_.push_back(x);
				this->list_js_seq_.push_back(x);
				x_prev_prev = x_prev;
				x_prev = x;
			}
		};

	std::vector<Elem>	PmergeMe::vectPairSortInsert(std::vector<Elem> prev_winners) {
		/* base case */
		if (prev_winners.size() == 1) {
			return prev_winners;
		}
		/* pre-base case */
		if (prev_winners.size() == 2) {
			if (!lessByValue(prev_winners[0], prev_winners[1]))
				std::swap(prev_winners[0], prev_winners[1]);
			return prev_winners;
		}
		/* we must break the winners from the upper level of recursion into pairs and sort */
		Elem odd = { -1, 0 };
		if (prev_winners.size() % 2 == 1) {
			odd = prev_winners[prev_winners.size() - 1]; // extract odd number into a local variable
			prev_winners.pop_back();
		}
		std::vector<Elem> winners;
		std::vector<Elem> losers;
		for (size_t i = 0; i < prev_winners.size(); i = i + 2) {
			Elem first = prev_winners[i];
			Elem second = prev_winners[i + 1];
			if (lessByValue(first, second))
				std::swap(first, second);
			winners.push_back(first);
			losers.push_back(second);
		}
		/* pair winers and losers together to be able to reorder losers after the rewound mains */
		std::vector<Elem> index_map;
		Elem elem = { -1, 0 };
		index_map.assign(this->max_id_, elem);
		for (size_t i = 0; i < winners.size(); i++) {
			index_map[winners[i].id] = losers[i];
		}
		/* base case hasn't yet been reached, we can recurse one level down */
		std::vector<Elem> new_winners = vectPairSortInsert(winners);
		/* sorted main rewound, we must reorder the pend after it now */
		for (size_t i = 0; i < losers.size(); i++) {
			losers[i] = index_map[new_winners[i].id];
		}
		/* add orphan to the pend*/
		if (odd.value != -1) {
			losers.push_back(odd);
		}
		/* now insert pends into the main */
		/* first, insert b1 */
		new_winners.insert((new_winners.begin()), losers[0]);
		/* now insert b3, b2; b5, b4 etc.*/
		for (size_t i = 0; this->vect_js_seq_[i] < losers.size(); i++) {
			size_t k = i + 2;
			for (size_t j = this->vect_js_seq_[i + 1]; j >= this->vect_js_seq_[i] + 1; j--) {
				if (this->vect_js_seq_[i + 1] > losers.size()) {
					for (size_t l = losers.size(); l >= this->vect_js_seq_[i] + 1; l--) {
						std::vector<Elem>::iterator upper_limit;
						if (static_cast<int>(new_winners.size()) > ((1 << k) - 1))
							upper_limit = new_winners.begin() + (1 << k) - 1;
						else
							upper_limit = new_winners.end();
						std::vector<Elem>::iterator It = std::lower_bound(new_winners.begin(),
						upper_limit, losers[l - 1], lessByValue);
						new_winners.insert(It, losers[l - 1]);
					}
					break;
				}
				std::vector<Elem>::iterator It = std::lower_bound(new_winners.begin(),
				new_winners.begin() + ((1 << k) - 1),
				losers[j - 1], lessByValue);
				new_winners.insert(It, losers[j - 1]);
			}
		}
		return new_winners;
	};

	std::list<Elem>	PmergeMe::listPairSortInsert(std::list<Elem> prev_winners) {
		/* base case */
		if (prev_winners.size() == 1) {
			return prev_winners;
		}
		/* pre-base case */
		std::list<Elem>::iterator It_elem_first = prev_winners.begin();
		std::list<Elem>::iterator It_elem_second = prev_winners.begin();
		++It_elem_second;
		if (prev_winners.size() == 2) {
			if (!lessByValue(*It_elem_first, *It_elem_second))
				std::swap(*It_elem_first, *It_elem_second);
			return prev_winners;
		}
		/* we must break the winners from the upper level of recursion into pairs and sort */
		Elem odd = { -1, 0 };
		if (prev_winners.size() % 2 == 1) {
			odd = prev_winners.back(); // extract odd number into a local variable
			prev_winners.pop_back();
		}
		std::list<Elem> winners;
		std::list<Elem> losers;
		It_elem_first = prev_winners.begin();
		It_elem_second = prev_winners.begin();
		++It_elem_second;
		for (size_t i = 0; i < prev_winners.size(); i = i + 2) {
			if (lessByValue(*It_elem_first, *It_elem_second))
				std::swap(*It_elem_first, *It_elem_second);
			winners.push_back(*It_elem_first);
			losers.push_back(*It_elem_second);
			++It_elem_first;
			++It_elem_first;
			++It_elem_second;
			if (It_elem_second != prev_winners.end())
				++It_elem_second;
		}
		/* pair winers and losers together to be able to reorder losers after the rewound mains */
		It_elem_first = winners.begin();
		It_elem_second = losers.begin();
		std::list<Pair> paired;
		for (size_t i = 0; i < winners.size(); i++) {
			Pair pair = {*It_elem_first, *It_elem_second};
			paired.push_back(pair);
			++It_elem_first;
			++It_elem_second;
		}
		std::list<Elem> new_winners = listPairSortInsert(winners);
		/* sorted main rewound, we must reorder the pend after it now */
		std::list<Elem>::iterator It_new_win = new_winners.begin();
		std::list<Pair>::iterator It_pair = paired.begin();
		std::list<Elem> new_losers;
		for ( ; It_new_win != new_winners.end(); ++It_new_win) {
			while (It_new_win->id != It_pair->big.id)
				++It_pair;
			new_losers.push_back(It_pair->small);
			paired.erase(It_pair);
			It_pair = paired.begin();
		}
		/* odd orphan to the pend*/
		if (odd.value != -1) {
			new_losers.push_back(odd);
		}
		/* now insert pends into the main */
		/* first, insert b1 */
		new_winners.push_front(new_losers.front());
		/* now insert b3, b2; b5, b4 etc.*/
		std::list<size_t>::iterator It_js_lower = this->list_js_seq_.begin();
		std::list<size_t>::iterator It_js_upper = this->list_js_seq_.begin();
		++It_js_upper;
		std::list<Elem>::iterator It_elem_upper_limit = new_winners.begin();
		std::list<Elem>::iterator It_elem_new_loser = new_losers.begin();
		for (size_t i = 0; *It_js_lower < new_losers.size(); i++) {
			size_t k = i + 2;
			for (size_t j = *It_js_upper; j >= *It_js_lower + 1; j--) {
				if (*It_js_upper > new_losers.size()) {
					for (size_t l = new_losers.size(); l >= *It_js_lower + 1; l--) {
						if (static_cast<int>(new_winners.size()) > ((1 << k) - 1))
							std::advance(It_elem_upper_limit, (1 << k) - 1);
						else
							It_elem_upper_limit = new_winners.end();
						std::advance(It_elem_new_loser, l - 1);
						std::list<Elem>::iterator It = std::lower_bound(new_winners.begin(),
						It_elem_upper_limit,
						*It_elem_new_loser, lessByValue);
						new_winners.insert(It,*It_elem_new_loser);
						It_elem_upper_limit = new_winners.begin();
						It_elem_new_loser = new_losers.begin();
					}
					break;
				}
				std::advance(It_elem_upper_limit, (1 << k) - 1);
				std::advance(It_elem_new_loser, j - 1);
				std::list<Elem>::iterator It = std::lower_bound(new_winners.begin(),
				It_elem_upper_limit,
				*It_elem_new_loser, lessByValue);
				new_winners.insert(It, *It_elem_new_loser);
				It_elem_upper_limit = new_winners.begin();
				It_elem_new_loser = new_losers.begin();
			}
			++It_js_lower;
			++It_js_upper;
		}
		return new_winners;
	};
