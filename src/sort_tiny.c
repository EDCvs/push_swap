/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_tiny.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ichimvis <ichimvis@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 00:00:00 by ichimvis          #+#    #+#             */
/*   Updated: 2026/12/22 15:48:52 by ichimvis         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

/**
 * @brief Sort exactly three ranks using at most two stack operations.
 * @param a Stack containing three ranks.
 */
static void	sort_three(t_stack *a)
{
	int	first;
	int	second;
	int	third;

	first = a->top->index;
	second = a->top->next->index;
	third = a->top->next->next->index;
	if (first > second && second < third && first < third)
		op_sa(a, 1);
	else if (first > second && second > third)
	{
		op_sa(a, 1);
		op_rra(a, 1);
	}
	else if (first > second && first > third)
		op_ra(a, 1);
	else if (first < second && first > third)
		op_rra(a, 1);
	else if (first < second && second > third)
	{
		op_sa(a, 1);
		op_ra(a, 1);
	}
}

/**
 * @brief Rotate the lowest remaining rank in A to the top.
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
 * @brief Sort up to five ranks with minimum selection and sort-three.
 * @param a Input and destination stack.
 * @param b Auxiliary stack for the smallest one or two ranks.
 */
void	sort_tiny(t_stack *a, t_stack *b)
{
	if (a->size == 2)
	{
		op_sa(a, 1);
		return ;
	}
	while (a->size > 3)
	{
		bring_min_to_top(a);
		op_pb(a, b, 1);
	}
	sort_three(a);
	while (b->size)
		op_pa(a, b, 1);
}
