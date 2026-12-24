#include "RPN.hpp"
#include <iostream>
#include <stdexcept>
#include <cctype>
#include <string>

	Rpn::Rpn() {};
	Rpn::Rpn(Rpn const & src) {
		this->stack_ = src.stack_;
	}
	Rpn & Rpn::operator= (Rpn const & rhs) {
		if (this != &rhs)
			this->stack_ = rhs.stack_;
		return *this;
	}

	Rpn::~Rpn() {};

	void	Rpn::calculateSum(char * input) {
		std::string str(input);
		if (str.empty())
			throw std::runtime_error("Error");
		for (size_t i = 0; i < str.size(); i++) {
			if (std::isspace(static_cast<unsigned char>(str[i])))
				continue;
			if (std::isdigit(static_cast<unsigned char>(str[i]))) {
				if (i != str.size() - 1 && std::isdigit(static_cast<unsigned char>(str[i + 1])))
					throw std::runtime_error("Error");
				double num = str[i] - '0';
					this->stack_.push(num);
				continue;
			}
			if (this->stack_.size() < 2)
				throw std::runtime_error("Error");
			double b = this->stack_.top();
			this->stack_.pop();
			double a = this->stack_.top();
			this->stack_.pop();
			double res = 0;
			switch (str[i]) {
				case '+': res = a + b; break;
				case '-': res = a - b; break;
				case '*': res = a * b; break;
				case '/': 
					if (b == 0)
						throw std::runtime_error("Error");
					res = a / b;
					break;
				default: throw std::runtime_error("Error");
			}
			this->stack_.push(res);
		}
		if (this->stack_.size() != 1)
			throw std::runtime_error("Error");
		std::cout << this->stack_.top() << std::endl;
	}