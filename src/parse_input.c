/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_input.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ichimvis <ichimvis@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 00:00:00 by ichimvis          #+#    #+#             */
/*   Updated: 2026/12/28 13:59:14 by ichimvis         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

/**
 * @brief Compare two null-terminated strings without a library function.
 * @param left First string.
 * @param right Second string.
 * @return 1 when both strings are identical, otherwise 0.
 */
static int	string_equal(const char *left, const char *right)
{
	int	position;

	position = 0;
	while (left[position] && right[position]
		&& left[position] == right[position])
		position++;
	return (left[position] == '\0' && right[position] == '\0');
}

/**
 * @brief Recognize and store one strategy flag.
 * @param argument Argument to inspect.
 * @param options Options updated when a strategy flag is found.
 * @return 1 when recognized, 0 when not a strategy, or -1 on conflict.
 */
static int	set_strategy(char *argument, t_options *options)
{
	t_strategy	strategy;

	if (string_equal(argument, "--simple"))
		strategy = STRATEGY_SIMPLE;
	else if (string_equal(argument, "--medium"))
		strategy = STRATEGY_MEDIUM;
	else if (string_equal(argument, "--complex"))
		strategy = STRATEGY_COMPLEX;
	else if (string_equal(argument, "--adaptive"))
		strategy = STRATEGY_ADAPTIVE;
	else
		return (0);
	if (options->strategy_set)
		return (-1);
	options->strategy = strategy;
	options->strategy_set = 1;
	return (1);
}

/**
 * @brief Parse a benchmark flag or delegate to the strategy-flag parser.
 * @param argument Argument to inspect.
 * @param options Program options updated by a recognized flag.
 * @return 1 when recognized, 0 when not an option, or -1 on duplicate flags.
 */
static int	parse_option(char *argument, t_options *options)
{
	if (string_equal(argument, "--bench"))
	{
		if (options->bench)
			return (-1);
		options->bench = 1;
		return (1);
	}
	return (set_strategy(argument, options));
}
/*
if (string_equal(argument, "--count-only"))
{
	if (options->count_only)
		return (-1);
	options->count_only = 1;
	return (1);
}
*/

/**
 * @brief Parse all strategy flags and integer arguments.
 * @param argc Number of command-line arguments.
 * @param argv Command-line argument strings.
 * @param stack Stack that receives parsed integer values.
 * @param options Receives the strategy and benchmark options.
 * @return 0 on success, or -1 for invalid arguments or conflicting options.
 */
int	parse_input(int argc, char **argv, t_stack *stack, t_options *options)
{
	int	i;
	int	option;

	options->strategy = STRATEGY_ADAPTIVE;
	options->strategy_set = 0;
	options->bench = 0;
	i = 1;
	while (i < argc)
	{
		option = parse_option(argv[i], options);
		if (option == -1 || (option == 0
				&& parse_argument(argv[i], stack) == -1))
			return (-1);
		i++;
	}
	return (0);
}
/*
options->count_only = 0;
*/
