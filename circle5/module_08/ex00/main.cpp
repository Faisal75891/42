/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fbaras <fbaras@student.42abudhabi.ae>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/24 13:57:32 by fbaras            #+#    #+#             */
/*   Updated: 2026/09/24 13:57:32 by fbaras           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <vector>
#include <list>
#include <deque>
#include "easyfind.hpp"

int	main(int, char**)
{
	std::vector<int>	v;
	v.push_back(10);
	v.push_back(20);
	v.push_back(30);

	std::list<int>	l;
	l.push_back(7);
	l.push_back(8);
	l.push_back(9);

	std::deque<int>	d;
	d.push_back(50);
	d.push_back(60);
	d.push_back(70);

	std::cout << easyFind(v, 10) << '\n';
	std::cout << easyFind(v, 20) << '\n';
	std::cout << easyFind(v, 30) << '\n';
	std::cout << easyFind(l, 7) << '\n';
	std::cout << easyFind(l, 8) << '\n';
	std::cout << easyFind(l, 9) << '\n';
	std::cout << easyFind(d, 50) << '\n';
	std::cout << easyFind(d, 60) << '\n';
	std::cout << easyFind(d, 70) << '\n';
	std::cout << "\nTesting Exceptions: \n";
	try
	{
		std::cout << easyFind(v, 11) << '\n';
	}
	catch(const std::exception& e)
	{
		std::cerr << e.what() << '\n';
	}
	try
	{
		std::cout << easyFind(l, 10) << '\n';
	}
	catch(const std::exception& e)
	{
		std::cerr << e.what() << '\n';
	}
	try
	{
		std::cout << easyFind(d, 120) << '\n';
	}
	catch(const std::exception& e)
	{
		std::cerr << e.what() << '\n';
	}
}
