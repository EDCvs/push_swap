/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ichimvis <ichimvis@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 00:00:00 by ichimvis          #+#    #+#             */
/*   Updated: 2026/12/22 14:52:32 by ichimvis         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

/**
 * @brief Test whether a character is an ASCII whitespace character.
 * @param c Character to test.
 * @return 1 for whitespace, otherwise 0.
 */
static int	is_space(char c)
{
	return (c == ' ' || (c >= '\t' && c <= '\r'));
}

/**
 * @brief Read an optional sign and advance the input cursor past it.
 * @param cursor Pointer to the current position in a number string.
 * @return -1 for a minus sign, or 1 for a plus sign or no sign.
 */
static int	parse_sign(const char **cursor)
{
	int	sign;

	sign = 1;
	if (**cursor == '-' || **cursor == '+')
	{
		if (**cursor == '-')
			sign = -1;
		(*cursor)++;
	}
	return (sign);
}

/**
 * @brief Check that a signed parsed magnitude fits in a C int.
 * @param number Non-negative magnitude accumulated from digits.
 * @param sign Sign returned by parse_sign().
 * @return 1 if the signed value is in range, otherwise 0.
 */
static int	number_in_range(long long number, int sign)
{
	number *= sign;
	return (number >= INT_MIN && number <= INT_MAX);
}

/**
 * @brief Parse one signed decimal integer and advance the cursor.
 * @param cursor Current position in a whitespace-separated argument.
 * @param value Receives the parsed integer on success.
 * @return 1 on success, or -1 for malformed or out-of-range input.
 */
static int	parse_number(const char **cursor, int *value)
{
	long long	number;
	int			sign;
	int			digits;

	number = 0;
	sign = parse_sign(cursor);
	digits = 0;
	while (**cursor >= '0' && **cursor <= '9')
	{
		number = number * 10 + (**cursor - '0');
		if (number > (long long)INT_MAX + 1)
			return (-1);
		(*cursor)++;
		digits++;
	}
	if (!digits || (**cursor && !is_space(**cursor))
		|| !number_in_range(number, sign))
		return (-1);
	number *= sign;
	*value = (int)number;
	return (1);
}

/**
 * @brief Parse every integer in one argument and append it to the stack.
 * @param text Argument containing one or more whitespace-separated integers.
 * @param stack Stack that receives each validated value.
 * @return 0 on success, or -1 for empty, invalid, duplicate, or failed input.
 */
int	parse_argument(const char *text, t_stack *stack)
{
	int	value;
	int	result;
	int	tokens;

	tokens = 0;
	while (*text)
	{
		while (*text && is_space(*text))
			text++;
		if (!*text)
			break ;
		result = parse_number(&text, &value);
		if (result == -1 || stack_has_value(stack, value))
			return (-1);
		if (stack_add_back(stack, value) == -1)
			return (-1);
		tokens++;
	}
	if (tokens == 0)
		return (-1);
	return (0);
}
