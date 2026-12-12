#include "BitcoinExchange.hpp"
#include <fstream>
#include <iostream>
#include <string>
#include <map>
#include <utility>
#include <cstdlib>

enum LineError
{
	None,
	NotPositiveNumber,
	BadDate,
	NumberTooLarge,
	IncompleteLine,
	Empty,
};

bool	incompleteLine(std::string line)
{
	(void)line;
	return false;
}

bool	invalidDate(std::string line)
{
	(void)line;

	return false;

}

bool	numberTooLarge(std::string line)
{
	(void)line;
	return false;

}

bool	notPositiveNumber(std::string line)
{

	(void)line;
	return false;
}


LineError	isValidLine(std::string line)
{
	if (incompleteLine(line)) return IncompleteLine;
	if (line.empty()) return Empty;
	if (invalidDate(line)) return BadDate;
	if (numberTooLarge(line)) return NumberTooLarge;
	if (notPositiveNumber(line)) return NotPositiveNumber;
	return None;
}

std::map<std::string, float> parseDataIntoMap(std::string path)
{
	std::string	line;
	LineError err;
	std::string	date;
	float	value;

	std::map<std::string, float>	db;
	std::ifstream	data(path.c_str());

	while (std::getline(data, line))
	{
		err = isValidLine(line); 
		if (err != None)
		{
			// delete map and return an empty one.
			db.clear();
			return std::map<std::string,float>();
		}
		else
		{
			// TODO: need a way to safely extract values
			date = line.substr(0, 10);
			value = static_cast<float>(strtod(line.substr(12, std::string::npos).c_str(), NULL));
			db.insert(std::pair<std::string, float>(date, value));
		}
	}

	return (db);
}

std::string errorToString(LineError err)
{
	switch (err)
	{
		case Empty:	return "Line is Empty.";
		case NotPositiveNumber: return "not a positive number.";
		case BadDate: return "bad input => [DATE]"; // TODO: figure out how to print the date
		case NumberTooLarge: return "too large a number.";
		case IncompleteLine: return "missing date or value";
		default: return "Unkown Error";
	}
}

// read input file
void	printValidExchangeRates(std::ifstream& input, std::map<std::string, float> data)
{
	std::string	line;
	LineError err;
	std::string	date;
	float	value;

	while (std::getline(input, line))
	{
		err = isValidLine(line);
		if (err != None)
		{
			std::cout << "Error: " << errorToString(err) << std::endl;
		}
		else
		{
			// TODO: need a way to safely extract values
			date = line.substr(0, 10);
			value = static_cast<float>(strtod(line.substr(12, std::string::npos).c_str(), NULL));

			// Look up dates. Can be cleaner
			std::map<std::string, float>::iterator it = data.lower_bound(date);
			if (it == data.end())
			{
				// IDK what to do here.
				it--;
			}
			else if (it->first == date)
			{
				// means we date is found!
			}
			else
			{
				// here we will point to the number before lower_bound
				if (it != data.begin())
					it--;
			}

			// print valid exchange rate
			std::cout << date << " => " << value << " = "
			<< static_cast<float>(it->second * value) << std::endl;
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
	std::map<std::string, float> data;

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
