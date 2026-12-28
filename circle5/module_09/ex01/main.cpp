#include "RPN.hpp"

int	main(int ac, char** av)
{
	if (ac != 2)
	{
        if (ac < 2)
		    std::cerr << "Must provide arguments\n";
        else
            std::cerr << "Too many arguments\n";
		return (1);
	}
	RPN	expression;
    const std::string a(av[1]);
	if (!expression.computeOutput(a))
	{
        std::cerr << "Error\n";
		return (1);
	}
	return (0);
}
