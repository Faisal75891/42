
#include "Span.hpp"

int	main(int, char**)
{
	Span bro(3);
	for (size_t i = 0; i < 4; i++)
	{
		try
		{
			bro.addNumber(i);
		}
		catch(const std::exception& e)
		{
			std::cerr << e.what() << '\n';
		}
	}
	bro.printSpan();
	std::cout << "shortest Span: " << bro.shortestSpan() << std::endl; // should be 1
	std::cout << "longest Span: " << bro.longestSpan() << std::endl; // should be 2
	Span sigma(10000);
	sigma.addNumber(10001, time(NULL));
	// sigma.printSpan();
	std::cout << "shortest Span: " << sigma.shortestSpan() << std::endl;
	std::cout << "longest Span: " << sigma.longestSpan() << std::endl;
}
