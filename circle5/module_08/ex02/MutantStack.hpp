
#pragma once

#include <deque>
#include <stack>
#include <iostream>

template <typename T, class Container = std::deque<T> >
class MutantStack : public std::stack<T, Container>
{
	public:
		typedef typename Container::iterator iterator;
		MutantStack();
        MutantStack(const MutantStack& );
        MutantStack& operator=(const MutantStack& );
        ~MutantStack();
		typename Container::iterator    begin();
		typename Container::iterator    end();
};

#include "MutantStack.tpp"