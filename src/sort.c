/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ichimvis <ichimvis@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 00:00:00 by ichimvis          #+#    #+#             */
/*   Updated: 2026/12/22 15:48:52 by ichimvis         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

/**
 * @brief Bring the largest remaining rank in B to its top and push it to A.
 * @param a Destination stack, which is built in ascending order.
 * @param b Source stack containing the remaining ranks.
 */
void	push_max_to_a(t_stack *a, t_stack *b)
{
	int	position;
	int	i;

	while (b->size)
	{
		position = find_max_position(b);
		if (position <= b->size / 2)
		{
			i = 0;
			while (i++ < position)
				op_rb(b, 1);
		}
		else
		{
			i = b->size - position;
			while (i-- > 0)
				op_rrb(b, 1);
		}
		op_pa(a, b, 1);
	}
}

/**
 * @brief Dispatch sorting to the selected concrete algorithm.
 * @param a Input stack, also used as the sorted output stack.
 * @param b Empty auxiliary stack.
 * @param strategy Selected simple, medium, or complex algorithm.
 */
void	sort_stack(t_stack *a, t_stack *b, t_strategy strategy)
{
	if (stack_is_sorted(a) || a->size < 2)
		return ;
	if (a->size <= 5)
	{
		sort_tiny(a, b);
		return ;
	}
	if (strategy == STRATEGY_SIMPLE)
		sort_simple(a, b);
	else if (strategy == STRATEGY_MEDIUM)
		sort_medium(a, b);
	else
		sort_complex(a, b);
}
