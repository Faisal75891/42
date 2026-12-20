#include "BitcoinExchange.hpp"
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

bool	incompleteLine(std::string line)
{
	std::string::size_type sep_pos;
	sep_pos = line.find('|');
	if (sep_pos == std::string::npos)
		return true;
	std::string date = line.substr(0, line.find(','));
	const std::string value = line.substr(sep_pos + 1);
	std::string whitespace = " \t\n\r\f\v";

	return (date.find_first_not_of(whitespace) == std::string::npos
		|| value.find_first_not_of(whitespace) == std::string::npos);
}

int	getDaysInMonth(int month, int year)
{
	switch (month)
	{
		case 2:
			return __isleap(year) ? 29 : 28; // <--- defined in time.h
		case 4: case 6: case 9: case 11:
			return 30;
		default:
			return (31);
	}
}

bool	validDate(std::string date)
{
	int	year = std::atoi(date.substr(0, date.find('-')).c_str());
	int	month = std::atoi(date.substr(date.find('-') + 1, date.find_last_of('-')).c_str());
	int	day = std::atoi(date.substr(date.find_last_of('-') + 1).c_str());

	// std::cout << year << "-" << month << "-" << day << std::endl;
	if (year < 2009 || month < 1 || month > 12)
		return false;
	int	maxDays = getDaysInMonth(month, year);
	return (day >= 1 && day <= maxDays);
}

bool	numberTooLarge(double value)
{
	return (value > 1000);
}

bool	positiveNumber(double value)
{
	return (value > 0);
}

// checks if the line  given is valid
ValidationResult	isValidLine(std::string line)
{
	std::string date = line.substr(0, line.find('|'));
	double value = strtod(line.substr(line.find('|') + 1, std::string::npos).c_str(), NULL);
	
	if (line.empty()) return ValidationResult(Empty, "");
	if (!validDate(date)) return ValidationResult(BadDate, date);
	if (incompleteLine(line)) return ValidationResult(IncompleteLine, "");
	if (numberTooLarge(value)) return ValidationResult(NumberTooLarge, date);
	if (!positiveNumber(value)) return ValidationResult(NotPositiveNumber, date);
	return ValidationResult(None, date);
}

// stores the csv inside map<>
std::map<std::string, double> parseDataIntoMap(std::string path)
{
	std::string	line;
	std::string	date;
	double	value;

	std::map<std::string, double>	db;
	std::ifstream	data(path.c_str());

	getline(data, line); // skip first line
	while (std::getline(data, line))
	{
		date = line.substr(0, line.find(','));
		value = strtod(line.substr(line.find(',') + 1, std::string::npos).c_str(), NULL);
		db.insert(std::pair<std::string, double>(date, value));
	}
	return (db);
}

std::string errorToString(const ValidationResult& result)
{
	switch (result.error)
	{
		case Empty:	return "Line is Empty.";
		case NotPositiveNumber: return "not a positive number.";
		case BadDate: return "bad input => " + result.date;
		case NumberTooLarge: return "too large a number.";
		case IncompleteLine: return "missing date or value";
		default: return "Unknown Error";
	}
}

// read input file
void	printValidExchangeRates(std::ifstream& input, std::map<std::string, double> data)
{
	std::string	line;
	ValidationResult result(None, "");
	std::string	date;
	double	value;
	char	*end;

	// skip first line
	getline(input, line);
	while (std::getline(input, line))
	{
		result = isValidLine(line);
		if (result.error != None)
		{
			std::cerr << "Error: " << errorToString(result) << std::endl;
		}
		else
		{
			date = result.date;
			date.erase(0, date.find_first_not_of(" \t\n\r\f\v"));
			date.erase(date.find_last_not_of(" \t\n\r\f\v") + 1);

			// Look up dates.
			std::map<std::string, double>::iterator it = data.upper_bound(date);
			if (it == data.begin())
			{
				std::cerr << "Error: no earlier exhange rates for " << date << std::endl;
				continue ;
			}
			--it;

			// // Extract value after the pipe 
			value = strtod(line.substr(line.find('|')+1).c_str(), &end);

			// prints valid exchange rate
			std::cout << date << " => " << value << " = "
			<< (it->second * value) << std::endl;
		}

	}
}

int	main(int ac, char** av)
{
	if (ac != 2)
	{
		std::cerr << "Usage: ./btc input.csv\n";
		return (1);
	}
	std::map<std::string, double> data;

	// Reads from the given data.
	data = parseDataIntoMap("cpp_09/data.csv");
	if (data.empty() || data.size() == 0) // <-- Idk about this checks
	{
		std::cerr << "Error: Couldn't Parse data.csv";
		return (1);
	}

// TODO: This file can be opened insid the print function
// It will be cleaner.
	// open user supplied file.
	std::ifstream input(av[1]);
	if (!input.is_open())
	{
		std::cerr << "Error: Couldn't open file\n";
		return (1);
	}

	printValidExchangeRates(input, data);

	input.close();
	return (0);
} 
