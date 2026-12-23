/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disorder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ichimvis <ichimvis@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 00:00:00 by ichimvis          #+#    #+#             */
/*   Updated: 2026/12/22 14:52:32 by ichimvis         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

/**
 * @brief Count pairs whose earlier rank is greater than their later rank.
 * @param stack Stack in its original input order.
 * @return Number of out-of-order pairs.
 */
static long long	count_mistakes(t_stack *stack)
{
	t_node		*first;
	t_node		*second;
	long long	mistakes;

	mistakes = 0;
	first = stack->top;
	while (first)
	{
		second = first->next;
		while (second)
		{
			if (first->index > second->index)
				mistakes++;
			second = second->next;
		}
		first = first->next;
	}
	return (mistakes);
}

/**
 * @brief Measure pair disorder as integer basis points from 0 to 10000.
 * @param stack Indexed input stack before sorting operations begin.
 * @return Disorder percentage multiplied by 100, truncated to an integer.
 */
int	measure_disorder(t_stack *stack)
{
	long long	pairs;
	long long	mistakes;

	if (stack->size < 2)
		return (0);
	pairs = (long long)stack->size * (stack->size - 1) / 2;
	mistakes = count_mistakes(stack);
	return (mistakes * 10000 / pairs);
}
