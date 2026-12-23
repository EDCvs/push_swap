/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   benchmark.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ichimvis <ichimvis@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 00:00:00 by ichimvis          #+#    #+#             */
/*   Updated: 2026/12/22 14:52:32 by ichimvis         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

/**
 * @brief Get the display name for a concrete strategy.
 * @param strategy Strategy whose short name is requested.
 * @return Static string for the strategy name.
 */
static char	*strategy_name(t_strategy strategy)
{
	if (strategy == STRATEGY_SIMPLE)
		return ("simple");
	if (strategy == STRATEGY_MEDIUM)
		return ("medium");
	return ("complex");
}

/**
 * @brief Get the operation-complexity label for a concrete strategy.
 * @param strategy Strategy whose complexity is requested.
 * @return Static string describing the expected operation growth.
 */
static char	*complexity_name(t_strategy strategy)
{
	if (strategy == STRATEGY_SIMPLE)
		return ("O(n^2)");
	if (strategy == STRATEGY_MEDIUM)
		return ("O(n*sqrt(n))");
	return ("O(n log n)");
}

/**
 * @brief Print one named operation count to standard error.
 * @param name Operation name to display.
 * @param count Number of times that operation was emitted.
 */
static void	print_count(char *name, int count)
{
	write_text(2, "[bench] ");
	write_text(2, name);
	write_text(2, ": ");
	write_number(2, count);
	write_text(2, "\n");
}

/**
 * @brief Print counters for all eleven allowed Push_swap operations.
 * @param stats Completed operation statistics.
 */
static void	print_counts(t_stats *stats)
{
	print_count("sa", stats->counts[0]);
	print_count("sb", stats->counts[1]);
	print_count("ss", stats->counts[2]);
	print_count("pa", stats->counts[3]);
	print_count("pb", stats->counts[4]);
	print_count("ra", stats->counts[5]);
	print_count("rb", stats->counts[6]);
	print_count("rr", stats->counts[7]);
	print_count("rra", stats->counts[8]);
	print_count("rrb", stats->counts[9]);
	print_count("rrr", stats->counts[10]);
}

/**
 * @brief Print disorder, chosen algorithm, complexity, and operation counts.
 * @param program Program state containing completed sort and benchmark data.
 */
void	print_benchmark(t_program *program)
{
	write_text(2, "[bench] disorder: ");
	write_percentage(2, program->disorder);
	write_text(2, "\n[bench] strategy: ");
	if (program->options.strategy == STRATEGY_ADAPTIVE)
		write_text(2, "adaptive -> ");
	write_text(2, strategy_name(program->selected));
	write_text(2, "\n[bench] complexity: ");
	write_text(2, complexity_name(program->selected));
	write_text(2, "\n[bench] total operations: ");
	write_number(2, program->stats.total);
	write_text(2, "\n");
	print_counts(&program->stats);
}
