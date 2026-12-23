/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ichimvis <ichimvis@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 00:00:00 by ichimvis          #+#    #+#             */
/*   Updated: 2026/12/22 14:52:32 by ichimvis         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

/**
 * @brief Prepare an empty stack and attach its operation-statistics record.
 * @param stack Stack to initialize.
 * @param stats Statistics updated when operations are printed.
 */
void	stack_init(t_stack *stack, t_stats *stats)
{
	stack->top = NULL;
	stack->size = 0;
	stack->stats = stats;
}

/**
 * @brief Allocate a node and append a value to the bottom of a stack.
 * @param stack Stack to append to.
 * @param value Integer stored in the new node.
 * @return 0 on success, or -1 if allocation fails.
 */
int	stack_add_back(t_stack *stack, int value)
{
	t_node	*node;
	t_node	*last;

	node = malloc(sizeof(t_node));
	if (!node)
		return (-1);
	node->value = value;
	node->index = 0;
	node->next = NULL;
	if (!stack->top)
		stack->top = node;
	else
	{
		last = stack->top;
		while (last->next)
			last = last->next;
		last->next = node;
	}
	stack->size++;
	return (0);
}

/**
 * @brief Check whether a stack already contains an integer.
 * @param stack Stack to search.
 * @param value Integer to find.
 * @return 1 if found, otherwise 0.
 */
int	stack_has_value(t_stack *stack, int value)
{
	t_node	*node;

	node = stack->top;
	while (node)
	{
		if (node->value == value)
			return (1);
		node = node->next;
	}
	return (0);
}

/**
 * @brief Free all nodes owned by a stack and reset it to an empty state.
 * @param stack Stack whose nodes must be released.
 */
void	stack_clear(t_stack *stack)
{
	t_node	*node;
	t_node	*next;

	node = stack->top;
	while (node)
	{
		next = node->next;
		free(node);
		node = next;
	}
	stack->top = NULL;
	stack->size = 0;
}
