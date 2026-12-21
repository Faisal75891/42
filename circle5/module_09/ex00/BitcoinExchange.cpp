#include "BitcoinExchange.hpp"

BitcoinExchange::BitcoinExchange()
{
	data = parseDataIntoMap("cpp_09/data.csv");
	if (data.empty() || data.size() == 0) // <-- Idk about this checks
	{
		std::cerr << "Error: Couldn't Parse data.csv";
	}
}

BitcoinExchange::~BitcoinExchange()
{
}

BitcoinExchange::BitcoinExchange(const BitcoinExchange& src)
{
    this->data = src.data;
}

BitcoinExchange& BitcoinExchange::operator=(const BitcoinExchange& src)
{
    if (this != &src)
        this->data = src.data;
    return *this;
    
}


bool	BitcoinExchange::incompleteLine(std::string line)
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

int	BitcoinExchange::getDaysInMonth(int month, int year)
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

bool	BitcoinExchange::validDate(std::string date)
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

bool	BitcoinExchange::numberTooLarge(double value)
{
	return (value > 1000);
}

bool	BitcoinExchange::positiveNumber(double value)
{
	return (value > 0);
}

// checks if the line  given is valid
ValidationResult	BitcoinExchange::isValidLine(std::string line)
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
std::map<std::string, double> BitcoinExchange::parseDataIntoMap(std::string path)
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

std::string BitcoinExchange::errorToString(const ValidationResult& result)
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
void	BitcoinExchange::printValidExchangeRates(std::ifstream& input)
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