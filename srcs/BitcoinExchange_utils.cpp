/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange_utils.cpp                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: itaharbo <itaharbo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/26 12:25:33 by itaharbo          #+#    #+#             */
/*   Updated: 2025/10/26 12:38:40 by itaharbo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"

void	skipSpaces(std::string &str)
{
	str.erase(0, str.find_first_not_of(" \t"));
	str.erase(str.find_last_not_of(" \t") + 1);
}

bool	BitcoinExchange::isValidDate(std::string const &date) const
{
	if (date.size() != 10 || date[4] != '-' || date[7] != '-')
		return false;

	int year = std::atoi(date.substr(0, 4).c_str());
	int month = std::atoi(date.substr(5, 2).c_str());
	int day = std::atoi(date.substr(8, 2).c_str());

	if (month < 1 || month > 12 || day < 1 || day > 31)
		return false;

	int	daysInMonth[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

	if (month == 2)
	{
		bool	isLeapYear = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);

		if (isLeapYear && day > 29)
			return false;
		else if (!isLeapYear && day > 28)
			return false;
	}
	else if (day > daysInMonth[month - 1])
		return false;

	return true;
}

float	BitcoinExchange::isValidValue(std::string const &value) const
{
	char	*endptr;
	float	val = std::strtof(value.c_str(), &endptr);

	if (endptr == value.c_str() || *endptr != '\0')
		throw std::runtime_error("Error: invalid value format.");
	if (val < 0.0f)
		throw std::runtime_error("Error: not a positive number.");
	if (val > 1000.0f)
		throw std::runtime_error("Error: value too large. Maximum allowed is 1000.");

	return val;
}

float	BitcoinExchange::findClosestRate(std::string const date) const
{
	std::map<std::string, float>::const_iterator	it = p_data.lower_bound(date);

	if (it == p_data.begin() && it->first != date)
		throw std::runtime_error("Error: no earlier date available");

	if (it == p_data.end() || it->first != date)
		--it;

	return it->second;
}
