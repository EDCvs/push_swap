/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_swap.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ichimvis <ichimvis>                        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+ +#+           */
/*   Created: 2026/12/22 00:00:00 by ichimvis          #+#    #+#             */
/*   Updated: 2026/12/22 00:00:00 by ichimvis         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

/**
 * @brief Perform the sa operation and optionally print its name.
 * @param a Stack A.
 * @param print Non-zero to print and count the operation.
 */
void	op_sa(t_stack *a, int print)
{
	stack_swap(a);
	emit_operation("sa", a, print);
}

/**
 * @brief Perform the sb operation and optionally print its name.
 * @param b Stack B.
 * @param print Non-zero to print and count the operation.
 */
void	op_sb(t_stack *b, int print)
{
	stack_swap(b);
	emit_operation("sb", b, print);
}

/**
 * @brief Swap the top pairs of both stacks and optionally print ss.
 * @param a Stack A.
 * @param b Stack B.
 * @param print Non-zero to print and count the combined operation.
 */
void	op_ss(t_stack *a, t_stack *b, int print)
{
	stack_swap(a);
	stack_swap(b);
	emit_operation("ss", a, print);
}
