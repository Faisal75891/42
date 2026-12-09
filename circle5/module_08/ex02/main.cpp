#include "MutantStack.hpp"
#include <list>

int main()
{
    typedef MutantStack<int> Container;
    Container mstack;
    mstack.push(5);
    mstack.push(17);

    {
        std::cout << "[testing copy constructor\n";
        Container test(mstack);
        Container test2;
        test2 = test;
        std::cout << "Good!]\n\n";
    }
    std::cout << mstack.top() << std::endl;
    
    mstack.pop();
        
    std::cout << mstack.size() << std::endl;

    mstack.push(3);
    mstack.push(5);
    mstack.push(737);
    mstack.push(0);

    Container::iterator it = mstack.begin();
    Container::iterator ite = mstack.end();

    ++it;
    --it;
    while (it != ite)
    {
        std::cout << *it << std::endl;
        ++it;
    }
    std::stack<int> s(mstack);

    Container copied(mstack);
    Container assigned;
    assigned = copied;
    const Container& constAssigned = assigned;
    Container::const_iterator constIt = constAssigned.begin();
    Container::const_iterator constEnd = constAssigned.end();
    int count = 0;
    while (constIt != constEnd)
    {
        ++count;
        ++constIt;
    }
    std::cout << "copied size: " << count << std::endl;

    MutantStack<int, std::list<int> > listStack;
    listStack.push(42);
    std::cout << "list-backed value: " << *listStack.begin() << std::endl;
    return 0;
}