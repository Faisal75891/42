#include "BitcoinExchange.hpp"

int	main(int ac, char** av)
{
    BitcoinExchange b;
	if (ac != 2)
	{
		std::cerr << "Usage: ./btc input.csv\n";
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

	b.printValidExchangeRates(input);

	input.close();
	return (0);
} 
