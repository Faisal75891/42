
#pragma once

#include <deque>
#include <stack>
#include <iostream>

template <typename T, class Container = std::deque<T> >
class MutantStack : public std::stack<T, Container>
{
	public:
		typedef typename Container::iterator iterator;
		typedef typename Container::const_iterator const_iterator;
		MutantStack();
        MutantStack(const MutantStack& );
        MutantStack& operator=(const MutantStack& );
        ~MutantStack();
		iterator begin();
		iterator end();
		const_iterator begin() const;
		const_iterator end() const;
};

#include "MutantStack.tpp"