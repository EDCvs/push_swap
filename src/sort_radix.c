/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_radix.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ichimvis <ichimvis@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 00:00:00 by ichimvis          #+#    #+#             */
/*   Updated: 2026/12/22 14:52:32 by ichimvis         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

/**
 * @brief Count binary digits needed to represent a non-negative rank.
 * @param max_index Largest rank to represent.
 * @return Number of significant bits, or zero when max_index is zero.
 */
static int	count_bits(int max_index)
{
	int	bits;

	bits = 0;
	while (max_index > 0)
	{
		max_index >>= 1;
		bits++;
	}
	return (bits);
}

/**
 * @brief Partition all ranks by one bit and restore the temporary B values.
 * @param a Stack whose ranks are being sorted.
 * @param b Auxiliary stack for ranks whose selected bit is zero.
 * @param bit Zero-based bit position to inspect.
 * @param total Number of values present at the start of this pass.
 */
static void	sort_bit(t_stack *a, t_stack *b, int bit, int total)
{
	int	position;

	position = 0;
	while (position++ < total)
	{
		if ((a->top->index & (1 << bit)) == 0)
			op_pb(a, b, 1);
		else
			op_ra(a, 1);
	}
	while (b->size)
		op_pa(a, b, 1);
}

/**
 * @brief Sort ranks with least-significant-bit-first binary radix passes.
 * @param a Input and destination stack.
 * @param b Auxiliary stack used during each bit pass.
 */
void	sort_complex(t_stack *a, t_stack *b)
{
	int	bits;
	int	bit;
	int	total;

	total = a->size;
	if (total < 2)
		return ;
	bits = count_bits(total - 1);
	bit = 0;
	while (bit < bits)
	{
		sort_bit(a, b, bit, total);
		bit++;
	}
}
