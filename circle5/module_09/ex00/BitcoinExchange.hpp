
#pragma once

#include <fstream>
#include <iostream>
#include <string>
#include <map>
#include <utility>
#include <cstdlib>
#include <time.h>

enum LineError
{
	None,
	NotPositiveNumber,
	BadDate,
	NumberTooLarge,
	IncompleteLine,
	Empty,
};

struct ValidationResult
{
	LineError	error;
	std::string	date;

	ValidationResult(LineError error, const std::string& date)
		: error(error), date(date) {}
};

class BitcoinExchange
{
    protected:
        std::map<std::string, double>   data;
	private:
    
		std::string errorToString(const ValidationResult& result);
        std::map<std::string, double> parseDataIntoMap(std::string path);
        ValidationResult	isValidLine(std::string line);
        bool	positiveNumber(double value);
        bool	numberTooLarge(double value);
        bool	validDate(std::string date);
        int	getDaysInMonth(int month, int year);
        bool	incompleteLine(std::string line);

	public:
		BitcoinExchange();
		BitcoinExchange(const BitcoinExchange& );
		BitcoinExchange& operator=(const BitcoinExchange& );
		~BitcoinExchange();

        void	printValidExchangeRates(std::ifstream& input);

};
