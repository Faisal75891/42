
#include "Span.hpp"
#include <vector>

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
	Span one(1);
	one.addNumber(42);
	try
	{
		one.shortestSpan();
	}
	catch (const std::exception& e)
	{
		std::cerr << e.what() << '\n';
	}

	Span sigma(10000);
	std::vector<int> values;
	for (int i = -5000; i < 5000; ++i)
		values.push_back(i);
	sigma.addNumber(values.begin(), values.end());
	std::cout << "shortest Span: " << sigma.shortestSpan() << std::endl;
	std::cout << "longest Span: " << sigma.longestSpan() << std::endl;
	try
	{
		sigma.addNumber(values.begin(), values.begin() + 1);
	}
	catch (const std::exception& e)
	{
		std::cerr << e.what() << '\n';
	}

	Span partial(3);
	partial.addNumber(10);
	try
	{
		partial.addNumber(values.begin(), values.begin() + 3);
	}
	catch (const std::exception& e)
	{
		std::cerr << e.what() << '\n';
	}
	std::cout << "numbers after rejected range: " << partial.getPos()
		<< std::endl;
}
