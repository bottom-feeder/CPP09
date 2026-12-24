#ifndef RPN_HPP
#define RPN_HPP

#include <stack>

class Rpn {
	private:
		std::stack<double>stack_;

	public:
		Rpn();
		Rpn(Rpn const & src);
		Rpn & operator =(Rpn const & rhs);
		~Rpn();

		void	calculateSum(char * input);
	};



#endif