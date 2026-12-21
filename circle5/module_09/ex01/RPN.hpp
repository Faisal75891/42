
#pragma once

#include <list>
#include <string>
#include <iostream>

class RPN
{
	protected:
		std::list<int>	stack;
	private:
		bool isValidValue( char );
	public:
		bool parseExpression( char* );
		bool computeOutput();
		RPN();
		RPN(const RPN& );
		RPN& operator=(const RPN& );
		~RPN();
};
