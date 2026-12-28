/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ichimvis <ichimvis>                        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 00:00:00 by ichimvis          #+#    #+#             */
/*   Updated: 2026/12/22 00:00:00 by ichimvis         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <limits.h>
# include <stdlib.h>
# include <unistd.h>

typedef enum e_strategy
{
	STRATEGY_SIMPLE,
	STRATEGY_MEDIUM,
	STRATEGY_COMPLEX,
	STRATEGY_ADAPTIVE
}					t_strategy;

typedef struct s_stats
{
	int				total;
	int				counts[11];
}					t_stats;
/*
int suppress_output;
*/

typedef struct s_options
{
	t_strategy		strategy;
	int				strategy_set;
	int				bench;
}					t_options;
/*
int count_only;
*/

typedef struct s_node
{
	int				value;
	int				index;
	struct s_node	*next;
}					t_node;

typedef struct s_stack
{
	t_node			*top;
	int				size;
	t_stats			*stats;
}					t_stack;

typedef struct s_program
{
	t_stack			a;
	t_stack			b;
	t_stats			stats;
	t_options		options;
	t_strategy		selected;
	int				disorder;
}					t_program;

void				stack_init(t_stack *stack, t_stats *stats);
int					stack_add_back(t_stack *stack, int value);
int					stack_has_value(t_stack *stack, int value);
void				stack_clear(t_stack *stack);
void				stack_set_indexes(t_stack *stack);
int					stack_is_sorted(t_stack *stack);
void				stack_swap(t_stack *stack);
void				stack_push(t_stack *to, t_stack *from);
void				stack_rotate(t_stack *stack);
void				stack_reverse_rotate(t_stack *stack);
void				emit_operation(char *name, t_stack *context, int print);
void				record_operation(t_stats *stats, char *name);
void				stats_init(t_stats *stats);

int					parse_input(int argc, char **argv, t_stack *stack,
						t_options *options);
int					parse_argument(const char *text, t_stack *stack);

void				op_sa(t_stack *a, int print);
void				op_sb(t_stack *b, int print);
void				op_ss(t_stack *a, t_stack *b, int print);
void				op_pa(t_stack *a, t_stack *b, int print);
void				op_pb(t_stack *a, t_stack *b, int print);
void				op_ra(t_stack *a, int print);
void				op_rb(t_stack *b, int print);
void				op_rr(t_stack *a, t_stack *b, int print);
void				op_rra(t_stack *a, int print);
void				op_rrb(t_stack *b, int print);
void				op_rrr(t_stack *a, t_stack *b, int print);

int					measure_disorder(t_stack *stack);
int					select_strategy(int requested, int disorder);
void				sort_stack(t_stack *a, t_stack *b, t_strategy strategy);
void				sort_simple(t_stack *a, t_stack *b);
void				sort_tiny(t_stack *a, t_stack *b);
void				sort_medium(t_stack *a, t_stack *b);
void				sort_complex(t_stack *a, t_stack *b);
void				push_chunks_to_b(t_stack *a, t_stack *b, int chunk_size);
void				push_max_to_a(t_stack *a, t_stack *b);
int					find_max_position(t_stack *stack);
int					find_min_position(t_stack *stack);
void				print_benchmark(t_program *program);
void				write_text(int fd, const char *text);
void				write_number(int fd, long long number);
void				write_percentage(int fd, long long basis_points);

#endif