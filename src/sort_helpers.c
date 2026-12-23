/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_helpers.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ichimvis <ichimvis@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 00:00:00 by ichimvis          #+#    #+#             */
/*   Updated: 2026/12/22 14:52:32 by ichimvis         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

/**
 * @brief Find the position of the greatest rank currently in a stack.
 * @param stack Stack to search.
 * @return Zero-based position from the top of the greatest rank.
 */
int	find_max_position(t_stack *stack)
{
	t_node	*node;
	int		max_index;
	int		position;
	int		max_position;

	node = stack->top;
	max_index = -1;
	position = 0;
	max_position = 0;
	while (node)
	{
		if (node->index > max_index)
		{
			max_index = node->index;
			max_position = position;
		}
		node = node->next;
		position++;
	}
	return (max_position);
}

/**
 * @brief Find the position of the smallest rank currently in a stack.
 * @param stack Stack to search.
 * @return Zero-based position from the top of the smallest rank.
 */
int	find_min_position(t_stack *stack)
{
	t_node	*node;
	int		min_index;
	int		position;
	int		min_position;

	node = stack->top;
	min_index = INT_MAX;
	position = 0;
	min_position = 0;
	while (node)
	{
		if (node->index < min_index)
		{
			min_index = node->index;
			min_position = position;
		}
		node = node->next;
		position++;
	}
	return (min_position);
}
