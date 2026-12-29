/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_moves.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ichimvis <ichimvis>                        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+ +#+           */
/*   Created: 2026/12/22 00:00:00 by ichimvis          #+#    #+#             */
/*   Updated: 2026/12/22 00:00:00 by ichimvis         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

/**
 * @brief Count and optionally print one operation instruction.
 * @param name Short operation name, such as "ra".
 * @param context Stack whose shared statistics record is updated.
 * @param print Non-zero to count and write the instruction to standard output.
 */
void	emit_operation(char *name, t_stack *context, int print)
{
	int	length;

	if (!print)
		return ;
	record_operation(context->stats, name);
	length = 0;
	while (name[length])
		length++;
	write(1, name, length);
	write(1, "\n", 1);
}
/*
if (context->stats->suppress_output)
	return ;
length = 0;
*/

/**
 * @brief Swap the top two nodes of a stack when at least two exist.
 * @param stack Stack to modify.
 */
void	stack_swap(t_stack *stack)
{
	t_node	*first;
	t_node	*second;

	if (stack->size < 2)
		return ;
	first = stack->top;
	second = first->next;
	first->next = second->next;
	second->next = first;
	stack->top = second;
}

/**
 * @brief Move the top node from one stack to the top of another.
 * @param to Destination stack.
 * @param from Source stack; unchanged when empty.
 */
void	stack_push(t_stack *to, t_stack *from)
{
	t_node	*node;

	if (!from->top)
		return ;
	node = from->top;
	from->top = node->next;
	from->size--;
	node->next = to->top;
	to->top = node;
	to->size++;
}

/**
 * @brief Move the top node of a stack to its bottom.
 * @param stack Stack to rotate.
 */
void	stack_rotate(t_stack *stack)
{
	t_node	*first;
	t_node	*last;

	if (stack->size < 2)
		return ;
	first = stack->top;
	stack->top = first->next;
	first->next = NULL;
	last = stack->top;
	while (last->next)
		last = last->next;
	last->next = first;
}

/**
 * @brief Move the bottom node of a stack to its top.
 * @param stack Stack to reverse-rotate.
 */
void	stack_reverse_rotate(t_stack *stack)
{
	t_node	*before_last;
	t_node	*last;

	if (stack->size < 2)
		return ;
	before_last = stack->top;
	while (before_last->next->next)
		before_last = before_last->next;
	last = before_last->next;
	before_last->next = NULL;
	last->next = stack->top;
	stack->top = last;
}
