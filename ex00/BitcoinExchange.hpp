#ifndef BITCOINEXCHANGE_HPP
#define BITCOINEXCHANGE_HPP

#include <map>
#include <string>

class Btc {
	private:
		std::map<std::string, double> exchange_;

	public:
		Btc();
		Btc(Btc const & src);
		Btc & operator =(Btc const & rhs);
		~Btc();

		void	parseExchange(char const * filename);
		void	calculateSum(char const * filename) const;
		bool	validateDate(std::string const & date) const;
		bool	validateValue(double const & value) const;
		double 	dateLookup(std::string const & date) const;
};

#endif