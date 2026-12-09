/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Span.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fbaras <fbaras@student.42abudhabi.ae>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 22:42:03 by fbaras            #+#    #+#             */
/*   Updated: 2026/12/03 22:42:03 by fbaras           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <vector>
#include <iostream>
#include <iterator>
#include <algorithm>
#include <climits>
#include <exception>
#include <ctime>

class Span
{
	private:
		std::vector<int>	storage;
		unsigned int		size;
		unsigned int		pos;
		Span();
	public:
		Span(unsigned int N);
		Span( const Span& );
		Span& operator=(const Span& );

		void			printSpan() const;

		void			addNumber(int number);
		void			addNumber(unsigned int range, std::time_t seed);
		template <typename InputIterator>
		void			addNumber(InputIterator first, InputIterator last);

		unsigned int	shortestSpan() const;
		unsigned int	longestSpan() const;

		unsigned int	getSize() const;
		unsigned int	getPos() const;	
		~Span();

		class 	VectorInvalidException : public std::exception
		{
			public:
				virtual const char	*what() const throw();
		};
		class ArrayFullException : public std::exception
		{
			public:
				virtual const char	*what() const throw();
		};
		class InvalidComparisonException : public std::exception
		{
			public:
				virtual const char	*what() const throw();
		};
};

template <typename InputIterator>
void	Span::addNumber(InputIterator first, InputIterator last)
{
	std::vector<int>	newNumbers(first, last);

	if (newNumbers.size() > this->size - this->pos)
		throw (Span::ArrayFullException());
	this->storage.insert(this->storage.end(), newNumbers.begin(),
		newNumbers.end());
	this->pos += static_cast<unsigned int>(newNumbers.size());
}
