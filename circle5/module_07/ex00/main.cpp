/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fbaras <fbaras@student.42abudhabi.ae>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/23 16:54:44 by fbaras            #+#    #+#             */
/*   Updated: 2026/09/23 16:54:44 by fbaras           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "whatever.hpp"
#include <iostream>
#include <string>

int	main(void)
{
	std::string	a = "hello, ", b = "world";
	std::cout << a << " " << b << '\n';
    std::cout << "[Swapping...]\n";
	::swap(a, b);

	std::cout << a << " " << b << '\n';
	std::cout << "min( a, b ) = " << ::min( a, b ) << std::endl;
	std::cout << "max( a, b ) = " << ::max( a, b ) << std::endl;
	std::string c = "chaine1";
	std::string d = "chaine2";
	std::cout << "c = " << c << ", d = " << d << std::endl;
    std::cout << "[Swapping...]\n";
	::swap(c, d);
	std::cout << "min( c, d ) = " << ::min( c, d ) << std::endl;
	std::cout << "max( c, d ) = " << ::max( c, d ) << std::endl;

    int num1 = 10, num2 = 11;
    std::cout << num1 << " " << num2 << std::endl;
    std::cout << "[Swapping...]\n";
    ::swap(num1, num2);
    std::cout << "num1 = " << num1 << ", num2 = " << num2 << std::endl;
	std::cout << "min( num1, num2 ) = " << ::min( num1, num2 ) << std::endl;
	std::cout << "max( num1, num2 ) = " << ::max( num1, num2 ) << std::endl;

}