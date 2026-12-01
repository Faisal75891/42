/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fbaras <fbaras@student.42abudhabi.ae>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/23 18:12:03 by fbaras            #+#    #+#             */
/*   Updated: 2026/09/23 18:12:03 by fbaras           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Array.hpp"
#include <iostream>
#include <cstdlib> // Required for srand() and rand()
#include <ctime>
#include <string>

// int main(void)
// {
//     int *a = new int();
//     std::cout << *a << '\n'; // <--- it is 0 by default
// }

#define MAX_VAL 10
int main(int, char**)
{
    Array<std::string> words(2);
    words[0] = "hello";
    words[1] = "world";
    Array<std::string> copied(words);
    Array<std::string> assigned;
    assigned = words;
    words[0] = "changed";
    if (copied[0] != "hello" || copied[1] != "world"
        || assigned[0] != "hello" || assigned[1] != "world")
    {
        std::cerr << "Array<std::string> copy test failed\n";
        return 1;
    }
    std::cout << "Array<std::string> copy test passed\n";

    Array<int> numbers(MAX_VAL);
    int* mirror = new int[MAX_VAL];
    srand(time(NULL));
    for (int i = 0; i < MAX_VAL; i++)
        std::cout << numbers[i] << std::endl;
    for (int i = 0; i < MAX_VAL; i++)
    {
        const int value = rand();
        numbers[i] = value;
        mirror[i] = value;
    }
    //SCOPE
    {
        Array<int> tmp;
        tmp = numbers;
        Array<int> test(tmp);
        std::cout << "Printing the values...\n";
        for (int i = 0; i < MAX_VAL; i++)
            std::cout << test[i] << std::endl;
        std::cout << "DONE\n";
    }

    for (int i = 0; i < MAX_VAL; i++)
    {
        if (mirror[i] != numbers[i])
        {
            std::cerr << "didn't save the same value!!" << std::endl;
            return 1;
        }
    }
    try
    {
        numbers[-2] = 0;
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }
    try
    {
        numbers[MAX_VAL - 1] = 0;
        std::cout << "value at numbers[MAX_VAL - 1] changed successfully\n";
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }

    for (int i = 0; i < MAX_VAL; i++)
    {
        numbers[i] = rand();
    }
    delete [] mirror;
    // Array will be free'd on its own.
    return 0;
}
