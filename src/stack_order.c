/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_order.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ichimvis <ichimvis@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 00:00:00 by ichimvis          #+#    #+#             */
/*   Updated: 2026/12/22 14:52:32 by ichimvis         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

/**
 * @brief Assign each node its zero-based position in ascending value order.
 * @param stack Stack whose nodes receive their sorted indexes.
 */
void	stack_set_indexes(t_stack *stack)
{
	t_node	*node;
	t_node	*other;

	node = stack->top;
	while (node)
	{
		node->index = 0;
		other = stack->top;
		while (other)
		{
			if (other->value < node->value)
				node->index++;
			other = other->next;
		}
		node = node->next;
	}
}

/**
 * @brief Check whether stack values are in ascending order from the top.
 * @param stack Stack to inspect.
 * @return 1 when sorted, otherwise 0.
 */
int	stack_is_sorted(t_stack *stack)
{
	t_node	*node;

	node = stack->top;
	while (node && node->next)
	{
		if (node->value > node->next->value)
			return (0);
		node = node->next;
	}
	return (1);
}
