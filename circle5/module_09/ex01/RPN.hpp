
#pragma once

#include <string>
#include <stack>
#include <sstream>
#include <iostream>

class RPN
{
	private:
	public:
		bool    computeOutput(const std::string& av);
		RPN();
		RPN(const RPN& );
		RPN& operator=(const RPN& );
		~RPN();
};
