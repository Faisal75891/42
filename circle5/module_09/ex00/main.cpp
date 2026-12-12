#include "BitcoinExchange.hpp"
#include <fstream>
#include <iostream>
#include <string>
#include <map>

int	main(int ac, char** av)
{
	std::ifstream input(av[1]);
	if (!input.is_open())
	{
		std::cerr << "Error: Couldn't open file\n";
		return (1);
	}
	std::string	line;
	while (std::getline(input, line))
	{
		// Suppose I have the map ready.
		std::map<std::string, float>::iterator it = data.lower_bound(&line[10]);
		std::cout << line << " = "
		<< it->second << std::endl;
	}

	input.close();
	return (0);
} 
