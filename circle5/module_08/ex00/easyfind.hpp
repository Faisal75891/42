/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   easyfind.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fbaras <fbaras@student.42abudhabi.ae>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/24 13:46:27 by fbaras            #+#    #+#             */
/*   Updated: 2026/09/24 13:46:27 by fbaras           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <algorithm>
#include <iterator>
#include <stdexcept>

template<typename T>
typename T::iterator	easyFind(T &container, int value)
{
	typename T::iterator found =
        std::find(container.begin(), container.end(), value);

	if (found == container.end())
		throw std::out_of_range("Not found");
	return (found);
}

template <typename T>
typename T::const_iterator	easyFind(const T &container, int value)
{
    typename T::const_iterator found =
        std::find(container.begin(), container.end(), value);

	if (found == container.end())
		throw std::out_of_range("Not found");
    return (found);
}
