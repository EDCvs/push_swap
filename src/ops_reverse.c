/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_reverse.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ichimvis <ichimvis>                        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+ +#+           */
/*   Created: 2026/12/22 00:00:00 by ichimvis          #+#    #+#             */
/*   Updated: 2026/12/22 00:00:00 by ichimvis         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

/**
 * @brief Reverse-rotate A and optionally print rra.
 * @param a Stack A.
 * @param print Non-zero to print and count the operation.
 */
void	op_rra(t_stack *a, int print)
{
	stack_reverse_rotate(a);
	emit_operation("rra", a, print);
}

/**
 * @brief Reverse-rotate B and optionally print rrb.
 * @param b Stack B.
 * @param print Non-zero to print and count the operation.
 */
void	op_rrb(t_stack *b, int print)
{
	stack_reverse_rotate(b);
	emit_operation("rrb", b, print);
}

/**
 * @brief Reverse-rotate both stacks and optionally print rrr.
 * @param a Stack A.
 * @param b Stack B.
 * @param print Non-zero to print and count the combined operation.
 */
void	op_rrr(t_stack *a, t_stack *b, int print)
{
	stack_reverse_rotate(a);
	stack_reverse_rotate(b);
	emit_operation("rrr", a, print);
}
