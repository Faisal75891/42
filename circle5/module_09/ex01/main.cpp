#include "RPN.hpp"

int	main(int ac, char** av)
{
	if (ac != 2)
	{
		std::cerr << "Must provide arguments\n";
		return (1);
	}
	RPN	expression;

	if (!expression.parseExpression(av[1]))
	{
		// std::cerr << "Unable to parse expression\n";
		std::cerr << "Error\n";
		return (1);
	}
	if (!expression.computeOutput())
	{
		std::cerr << "Error\n";
	}
	return (0);
}
