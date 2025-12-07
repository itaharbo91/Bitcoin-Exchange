/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: itaharbo <itaharbo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/24 14:57:48 by itaharbo          #+#    #+#             */
/*   Updated: 2025/10/26 12:33:56 by itaharbo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BITCOINEXCHANGE_HPP
# define BITCOINEXCHANGE_HPP

# include <iostream>
# include <string>
# include <sstream>
# include <fstream>
# include <algorithm>
# include <map>
# include <queue>

class BitcoinExchange
{
public:

	BitcoinExchange();
	BitcoinExchange(char const *inputFile);
	BitcoinExchange(BitcoinExchange const &cpy);
	~BitcoinExchange();

	BitcoinExchange&	operator=(BitcoinExchange const &other);

	void	print();

private:

	std::map<std::string, float>	p_data;
	std::queue<std::string>			p_fluxQueue;
	std::string const				p_dataFile;

	void	extractData(std::string const dataFile);
	void	extractInput(char const *inputFile);

	bool	isValidDate(std::string const &date) const;
	float	isValidValue(std::string const &value) const;
	float	findClosestRate(std::string const date) const;
};

void	skipSpaces(std::string &str);

#endif
