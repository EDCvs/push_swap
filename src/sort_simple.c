/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_simple.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ichimvis <ichimvis@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 00:00:00 by ichimvis          #+#    #+#             */
/*   Updated: 2026/12/22 14:52:32 by ichimvis         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

/**
 * @brief Rotate the smallest rank in A to its top using the shorter direction.
 * @param a Stack to rotate.
 */
static void	bring_min_to_top(t_stack *a)
{
	int	position;
	int	i;

	position = find_min_position(a);
	if (position <= a->size / 2)
	{
		i = 0;
		while (i++ < position)
			op_ra(a, 1);
	}
	else
	{
		i = a->size - position;
		while (i-- > 0)
			op_rra(a, 1);
	}
}

/**
 * @brief Repeatedly select minimum ranks and move them through stack B.
 * @param a Input and destination stack.
 * @param b Auxiliary stack holding selected ranks temporarily.
 */
void	sort_simple(t_stack *a, t_stack *b)
{
	while (a->size)
	{
		bring_min_to_top(a);
		op_pb(a, b, 1);
	}
	while (b->size)
		op_pa(a, b, 1);
}
