/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_rotate.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ichimvis <ichimvis>                        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+ +#+           */
/*   Created: 2026/12/22 00:00:00 by ichimvis          #+#    #+#             */
/*   Updated: 2026/12/22 00:00:00 by ichimvis         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

/**
 * @brief Rotate A upward and optionally print ra.
 * @param a Stack A.
 * @param print Non-zero to print and count the operation.
 */
void	op_ra(t_stack *a, int print)
{
	stack_rotate(a);
	emit_operation("ra", a, print);
}

/**
 * @brief Rotate B upward and optionally print rb.
 * @param b Stack B.
 * @param print Non-zero to print and count the operation.
 */
void	op_rb(t_stack *b, int print)
{
	stack_rotate(b);
	emit_operation("rb", b, print);
}

/**
 * @brief Rotate both stacks upward and optionally print rr.
 * @param a Stack A.
 * @param b Stack B.
 * @param print Non-zero to print and count the combined operation.
 */
void	op_rr(t_stack *a, t_stack *b, int print)
{
	stack_rotate(a);
	stack_rotate(b);
	emit_operation("rr", a, print);
}
