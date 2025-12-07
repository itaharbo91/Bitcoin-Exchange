/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: itaharbo <itaharbo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/24 15:00:34 by itaharbo          #+#    #+#             */
/*   Updated: 2025/10/26 12:38:04 by itaharbo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"

BitcoinExchange::BitcoinExchange() : p_dataFile("data.csv")
{
	extractData(p_dataFile);
}

BitcoinExchange::BitcoinExchange(char const *inputFile) : p_dataFile("data.csv")
{
	try
	{
		extractData(p_dataFile);
		extractInput(inputFile);
	}
	catch (std::runtime_error &e)
	{
		p_fluxQueue.push(e.what());
	}
}

BitcoinExchange::BitcoinExchange(BitcoinExchange const &cpy) : p_data(cpy.p_data), p_dataFile(cpy.p_dataFile)
{
}

BitcoinExchange::~BitcoinExchange()
{
}

BitcoinExchange&	BitcoinExchange::operator=(BitcoinExchange const &other)
{
	if (this != &other)
		p_data = other.p_data;
	return *this;
}

void	BitcoinExchange::print()
{
	while (!p_fluxQueue.empty())
	{
		std::cout << p_fluxQueue.front() << std::endl;
		p_fluxQueue.pop();
	}
}
