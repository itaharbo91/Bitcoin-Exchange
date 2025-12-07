/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange_input.cpp                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: itaharbo <itaharbo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/26 12:25:45 by itaharbo          #+#    #+#             */
/*   Updated: 2025/10/26 12:37:05 by itaharbo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"

void	BitcoinExchange::extractInput(char const *inputFile)
{
	std::string const	file(inputFile);
	std::ifstream		myFlux(file.c_str());
	if (!myFlux)
		throw std::runtime_error("Error: could not open input file.");

	std::string	line;
	std::getline(myFlux, line);
	if (line != "date | value")
		throw std::runtime_error("Error: bad input file header.");
	
	while (std::getline(myFlux, line))
	{
		if (line.empty())
			continue ;

		size_t	delimiterPos = line.find('|');
		if (delimiterPos == std::string::npos)
		{
			std::ostringstream	errMsg;
			errMsg << "Error: bad input => " << line;
			p_fluxQueue.push(errMsg.str());
			continue ;
		}

		std::string	date = line.substr(0, delimiterPos);
		std::string	value = line.substr(delimiterPos + 1);

		// Effacer les espaces
		skipSpaces(date);
		skipSpaces(value);
	
		if (!isValidDate(date))
		{
			std::ostringstream	errMsg;

			errMsg << "Error: bad date format => " << date;
			p_fluxQueue.push(errMsg.str());
			continue ;
		}
		
		try
		{
			float				valueFloat = isValidValue(value);
			float				rate = findClosestRate(date);
			float				result = valueFloat * rate;
			std::ostringstream	resultStream;

			resultStream << date << " => " << valueFloat << " = " << result;
			p_fluxQueue.push(resultStream.str());
		}
		catch (std::runtime_error &e)
		{
			p_fluxQueue.push(e.what());
			continue ;
		}
	}
}
