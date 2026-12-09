
#include "Span.hpp"
#include <cstdlib>

Span::Span(): size(0), pos(0)
{

}


Span::Span(unsigned int N) : size(N), pos(0)
{
	storage.reserve(N);
}

Span::Span( const Span& src ) : storage(src.storage), size(src.size), pos(src.pos) 
{
}

Span::~Span()
{

}

Span& Span::operator=(const Span& other )
{
	if (this != &other)
	{
		this->storage = other.storage;
		this->size = other.size;
		this->pos = other.pos;
	}
	return (*this);
}

void	Span::printSpan() const
{
	for (size_t i = 0; i < storage.size(); ++i)
	{
		std::cout << storage[i] << std::endl;
	}
}

void			Span::addNumber(int number)
{
	if (this->pos >= this->size)
		throw (Span::ArrayFullException());
	else
	{
		this->storage.push_back(number);
		this->pos++;
	}
}

void			Span::addNumber(unsigned int range, std::time_t seed)
{
	std::srand(seed);
	for (size_t i = 0; i < range; i++)
	{
		try
		{
			addNumber(std::rand());
		}
		catch(const std::exception& e)
		{
			std::cerr << e.what() << '\n';
		}
		
	}
}

unsigned int	Span::longestSpan() const
{
	if (storage.size() < 2)
		throw (Span::InvalidComparisonException());
	std::vector<int> tmp(this->storage);

	std::sort (tmp.begin(), tmp.end());
	int	high, low;
	high = tmp.back();
	low = tmp.front();
	return (static_cast<unsigned int>(high) - static_cast<unsigned int>(low));
}

unsigned int	Span::shortestSpan() const
{
	if (storage.size() < 2)
		throw (Span::InvalidComparisonException());
	std::vector<int> tmp(storage);

	std::sort(tmp.begin(), tmp.end());
	unsigned int	s = UINT_MAX;
	std::vector<int>::iterator	it = tmp.begin();
	std::vector<int>::iterator	it_next = tmp.begin() + 1;
	while(it_next != tmp.end())
	{
		unsigned int span = static_cast<unsigned int>(*it_next)
			- static_cast<unsigned int>(*it);
		if (span < s)
			s = span;
		it++;
		it_next++;
	}
	return (s);
}

unsigned int	Span::getSize() const
{
	return (size);   
}

unsigned int	Span::getPos() const
{
	return (pos);    
}

const	char	*Span::InvalidComparisonException::what() const throw()
{
	return ("Error: more than one element is needed to compare");
}

const	char	*Span::ArrayFullException::what() const throw()
{
	return ("Error: Can't add element array is full!");
}

const	char	*Span::VectorInvalidException::what() const throw()
{
	return ("Error: Invalid or broken vector");
}