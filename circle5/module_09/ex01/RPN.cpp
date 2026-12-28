#include "RPN.hpp"

static bool    doOperation(char op, int left, int right, int& result)
{
    switch (op)
    {
        case '+':
            result = left + right;
            return (true);
        case '-':
            result = left - right;
            return (true);
        case '*':
            result = left * right;
            return (true);
        case '/': // TOOD: handle division by zero.
            if (left == 0 || right == 0)
                return (false);
            result = left / right;
            return (true);
        default:
            return (false);
    }
}

bool RPN::computeOutput(const std::string& av)
{
    std::stack<int> stack;
    std::istringstream  input(av);
    std::string digit;

    while (input >> digit)
    {
        if (digit.length() == 1 && digit[0] >= '0' && digit[0] <= '9')
        {
            int value = digit[0] - '0';
            stack.push(value);
        }
        else if (digit.length() == 1 && (digit[0] == '+' || digit[0] == '-' || digit[0] == '*' || digit[0] == '/'))
        {
            if (stack.size() < 2)
            {
                return (false);
            }
            int right = stack.top();
            stack.pop();
            int left = stack.top();
            stack.pop();
            int result;
            if (!doOperation(digit[0], left, right, result))
            {
                return (false);
            }
            stack.push(result);
        }
        else
        {
            return (false);
        }
    }
    if (stack.size() != 1)
    {
        return (false);
    }
    std::cout << stack.top() << std::endl;
    return (true);
}

RPN::RPN()
{
}

RPN::RPN(const RPN& )
{

}

RPN& RPN::operator=(const RPN& )
{
    return (*this);
}

RPN::~RPN()
{

}
