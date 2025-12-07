/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange_data.cpp                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: itaharbo <itaharbo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/26 12:32:22 by itaharbo          #+#    #+#             */
/*   Updated: 2025/10/26 12:32:49 by itaharbo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"

void	BitcoinExchange::extractData(std::string const dataFile)
{
	std::ifstream		myFlux(dataFile.c_str());
	if (!myFlux)
		throw std::runtime_error("Error: could not open data file.");

	std::string	line;
	std::getline(myFlux, line); // Evite la ligne d'en-tête

	while (std::getline(myFlux, line))
	{
		if (line.empty())
			continue ;

		size_t	delimiterPos = line.find(',');
		if (delimiterPos == std::string::npos)
			continue ;

		std::string	date = line.substr(0, delimiterPos);
		std::string	value = line.substr(delimiterPos + 1);

		skipSpaces(date);
		skipSpaces(value);

		if (!isValidDate(date))
		{
			std::cerr << "Error: bad date format in data file => " << date << std::endl;
			continue ;
		}

		try
		{
			char	*endptr;
			float	valueFloat = std::strtof(value.c_str(), &endptr);

			if (endptr == value.c_str() || *endptr != '\0')
				throw std::runtime_error("Error: invalid value format.");
			p_data[date] = valueFloat;
		}
		catch (std::runtime_error &e)
		{
			std::cerr << e.what() << " in data file for date => " << date << std::endl;
			continue ;
		}
	}
}
