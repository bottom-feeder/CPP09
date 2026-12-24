#include "BitcoinExchange.hpp"
#include <iostream>
#include <fstream>
#include <stdexcept>
#include <sstream>
#include <cctype>
#include <iomanip>

	Btc::Btc() {}
	Btc::Btc(Btc const & src) {
		this->exchange_ = src.exchange_;
	}
	Btc & Btc::operator =(Btc const & rhs) {
		if (this != &rhs)
			this->exchange_ = rhs.exchange_;
		return *this;
	}
	Btc::~Btc() {}

	void	Btc::parseExchange(char const * filename) {
		std::ifstream	ifs;
		ifs.open(filename);
		if (ifs.fail())
			throw std::runtime_error("Input file cannot be found or read");
		while(ifs.good()) {
			std::string	buf;
			getline(ifs, buf);
			if (ifs.fail())
				break;
			std::string::size_type	n = buf.find(",");
			if (n == std::string::npos)
				continue;
			std::string	date = buf.substr(0, n);
			if (date == "date")
				continue;
			std::string	rate_buf = buf.substr(n + 1);
			double	rate = 0.0;
			std::istringstream is(rate_buf);
			is >> rate;
			if (is.fail() || !(is >> std::ws).eof())
				throw std::runtime_error("Input data is corrupt");
			this->exchange_[date] = rate;
		}
	}

	double Btc::dateLookup(std::string const & date) const {
		std::map<std::string, double>::const_iterator it = 
		this->exchange_.upper_bound(date);
		if (it == this->exchange_.begin()) {
			std::cout << "Error: BTC didn't exist back then" << std::endl;
			return -1.0;
		}
		--it;
		return it->second;
	}

	bool	Btc::validateValue(double const & value) const {
		if (value < 0) {
			std::cout << "Error: not a positive number" << std::endl;
			return false;
		}
		if (value > 1000) {
			std::cout << "Error: too large a number" << std::endl;
			return false;
		}
		return true;
	}

	bool	Btc::validateDate(std::string const & date) const {
		if (date.size() != 10) {
			return false;
		}
		if (!std::isdigit(static_cast<unsigned char>(date[0])))
			return false;
		if (!std::isdigit(static_cast<unsigned char>(date[1])))
			return false;
		if (!std::isdigit(static_cast<unsigned char>(date[2])))
			return false;
		if (!std::isdigit(static_cast<unsigned char>(date[3])))
			return false;
		if (date.find_first_of('-') != 4) {
			return false;
		}
		if (date.find_last_of('-') != 7) {
			return false;
		}
		if ((date[5] == '0' && date[6] == '0') || !std::isdigit(static_cast<unsigned char>(date[6]))) {
			return false;
		}
		if ((date[5] != '0' && date[5] != '1') || !std::isdigit(static_cast<unsigned char>(date[5]))) {
			return false;
		}
		if (date[5] == '1' && (date[6] != '0' && date[6] != '1' && date[6] != '2')) {
			return false;
		}
		if ((date[8] == '0' && date[9] == '0')
			|| !std::isdigit(static_cast<unsigned char>(date[9]))) {
			return false;
		}
		if ((date[8] != '0' && date[8] != '1' && date[8] != '2' && date[8] != '3')
			|| !std::isdigit(static_cast<unsigned char>(date[8]))) {
			return false;
		}
		if (date[8] == '3' && (date[9] != '0' && date[9] != '1')) {
			return false;
		}
		std::istringstream is(date);
		int year;
		is >> year;
		int month;
		is >> month;
		month *= -1;
		int day;
		is >> day;
		day *= -1;
		if ( day == 31 && ( month == 2 || month == 4 || month == 6
		|| month == 9 || month == 11) ) {
			return false;
		}
		if ( day == 30 && month == 2 ) {
				return false;
		}
		if ( ( year % 4 != 0 || (year % 100 == 0 && year % 400 != 0) )
			&& month == 2 && day == 29) {
			return false;
		}
		return true;
	}

	void	Btc::calculateSum(char const * filename) const {
		std::ifstream	ifs;
		ifs.open(filename);
		if (ifs.fail())
			throw std::runtime_error("Input file cannot be found or read");
		int c = ifs.peek();
		if (c == EOF)
			throw std::runtime_error("Empty file!");
		while(ifs.good()) {
			std::string	buf;
			getline(ifs, buf);
			if (ifs.fail())
				break;
			std::string::size_type n = buf.find(" | ");
			if (n == std::string::npos) {
				std::cout << "Error: bad input => " << buf << std::endl;
				continue;
			}
			std::string date = buf.substr(0, n);
			if (date == "date")
				continue;
			if (validateDate(date) == false) {
				std::cout << "Error: bad input => " << date << std::endl;
				continue;
			}
			std::string value_buf = buf.substr(n + 3);
			std::istringstream iss(value_buf);

			double	value;
			if (!(iss >> value) || !(iss >> std::ws).eof()) {
				std::cout << "Error: bad input => " << value_buf << std::endl;
				continue;
			}
			if (validateValue(value) == false)
				continue;
			double mux = dateLookup(date);
			if (mux == -1.0)
				continue;
			std::cout << date << " => " << value << " = " << value * mux << std::endl;
		}
	}
