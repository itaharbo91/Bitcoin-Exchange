/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: itaharbo <itaharbo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/24 15:12:17 by itaharbo          #+#    #+#             */
/*   Updated: 2025/10/25 20:11:27 by itaharbo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"

int	main(int ac, char **av)
{
	if (ac != 2)
		return std::cerr << "Usage: ./btc <file_path>" << std::endl, EXIT_FAILURE;

	BitcoinExchange	btc(av[1]);
	btc.print();

	return EXIT_SUCCESS;
}
