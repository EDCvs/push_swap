/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_push.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ichimvis <ichimvis>                        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+ +#+           */
/*   Created: 2026/12/22 00:00:00 by ichimvis          #+#    #+#             */
/*   Updated: 2026/12/22 00:00:00 by ichimvis         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

/**
 * @brief Move the top node from B to A and optionally print pa.
 * @param a Destination stack.
 * @param b Source stack.
 * @param print Non-zero to print and count the operation.
 */
void	op_pa(t_stack *a, t_stack *b, int print)
{
	stack_push(a, b);
	emit_operation("pa", a, print);
}

/**
 * @brief Move the top node from A to B and optionally print pb.
 * @param a Source stack.
 * @param b Destination stack.
 * @param print Non-zero to print and count the operation.
 */
void	op_pb(t_stack *a, t_stack *b, int print)
{
	stack_push(b, a);
	emit_operation("pb", a, print);
}
