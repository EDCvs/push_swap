/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   output.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ichimvis <ichimvis@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 00:00:00 by ichimvis          #+#    #+#             */
/*   Updated: 2026/12/23 11:51:06 by ichimvis         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

/**
 * @brief Write a null-terminated string using the write function.
 * @param fd File descriptor receiving the text.
 * @param text String to write.
 */
void	write_text(int fd, const char *text)
{
	int	length;

	length = 0;
	while (text[length])
		length++;
	write(fd, text, length);
}

/**
 * @brief Write a signed decimal integer without formatted I/O.
 * @param fd File descriptor receiving the digits.
 * @param number Integer to print.
 */
void	write_number(int fd, long long number)
{
	char	digits[20];
	int		length;

	length = 0;
	if (number < 0)
	{
		write(fd, "-", 1);
		number = -number;
	}
	if (number == 0)
		digits[length++] = '0';
	while (number > 0)
	{
		digits[length++] = '0' + number % 10;
		number /= 10;
	}
	while (length-- > 0)
		write(fd, &digits[length], 1);
}

/**
 * @brief Write basis points as a percentage with exactly two decimal places.
 * @param fd File descriptor receiving the formatted percentage.
 * @param basis_points Percentage value multiplied by 100.
 */
void	write_percentage(int fd, long long basis_points)
{
	write_number(fd, basis_points / 100);
	write_text(fd, ".");
	if (basis_points % 100 < 10)
		write_text(fd, "0");
	write_number(fd, basis_points % 100);
	write_text(fd, "%");
}
