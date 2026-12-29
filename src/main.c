/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ichimvis <ichimvis@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 00:00:00 by ichimvis          #+#    #+#             */
/*   Updated: 2026/12/29 09:14:41 by ichimvis         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

/**
 * @brief Initialize shared state, validate arguments, and assign sorted ranks.
 * @param argc Number of command-line arguments.
 * @param argv Command-line argument strings.
 * @param program Program state to initialize and populate.
 * @return 0 on success, or -1 when input validation fails.
 */
static int	start_program(int argc, char **argv, t_program *program)
{
	stats_init(&program->stats);
	stack_init(&program->a, &program->stats);
	stack_init(&program->b, &program->stats);
	if (parse_input(argc, argv, &program->a, &program->options) == -1)
		return (-1);
	stack_set_indexes(&program->a);
	return (0);
}

/**
 * @brief Measure input disorder, choose a strategy, sort, and report if asked.
 * @param program Initialized program state containing both stacks and options.
 */
static void	run_program(t_program *program)
{
	program->disorder = measure_disorder(&program->a);
	program->selected = select_strategy(program->options.strategy,
			program->disorder);
	sort_stack(&program->a, &program->b, program->selected);
	if (program->options.bench)
		print_benchmark(program);
}
/*
program->stats.supress_output = program->options.count_only;
sort_stack(&program->a, &program->b, program->selected);
if (program->options.count_only)
{
	write_number(1, program->stats.total);
	write_text(1, "\n");
}
*/

/**
 * @brief Run Push_swap, handle invalid input, and release stack memory.
 * @param argc Number of command-line arguments.
 * @param argv Command-line argument strings.
 * @return 0 on success, 1 when arguments are invalid.
 */
int	main(int argc, char **argv)
{
	t_program	program;

	if (argc == 1)
		return (0);
	if (start_program(argc, argv, &program) == -1)
	{
		write(2, "Error\n", 6);
		stack_clear(&program.a);
		stack_clear(&program.b);
		return (1);
	}
	run_program(&program);
	stack_clear(&program.a);
	stack_clear(&program.b);
	return (0);
}
