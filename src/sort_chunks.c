/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_chunks.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ichimvis <ichimvis@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 00:00:00 by ichimvis          #+#    #+#             */
/*   Updated: 2026/12/22 14:52:32 by ichimvis         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

/**
 * @brief Push A's top rank to B and position lower-half ranks below the top.
 * @param a Source stack being scanned.
 * @param b Destination stack receiving the current chunk.
 * @param end Highest rank included in this chunk.
 * @param pivot Boundary between the lower and upper chunk halves.
 */
static void	push_index_to_b(t_stack *a, t_stack *b, int end, int pivot)
{
	int	index;

	index = a->top->index;
	op_pb(a, b, 1);
	if (index < pivot && b->size > 1)
	{
		if (a->top && a->top->index > end)
			op_rr(a, b, 1);
		else
			op_rb(b, 1);
	}
}

/**
 * @brief Move every rank in one index interval from A into B.
 * @param a Stack being scanned for ranks in the interval.
 * @param b Stack receiving those ranks.
 * @param start First rank in the interval.
 * @param end Last rank in the interval.
 */
static void	push_chunk(t_stack *a, t_stack *b, int start, int end)
{
	int	pushed;
	int	target;
	int	pivot;

	pushed = 0;
	target = end - start + 1;
	pivot = start + target / 2;
	while (pushed < target)
	{
		if (a->top->index <= end)
		{
			push_index_to_b(a, b, end, pivot);
			pushed++;
		}
		else
			op_ra(a, 1);
	}
}

/**
 * @brief Move consecutive rank intervals from A to B.
 * @param a Stack containing the ranks to distribute.
 * @param b Auxiliary stack receiving distributed ranks.
 * @param chunk_size Number of ranks in each interval.
 */
void	push_chunks_to_b(t_stack *a, t_stack *b, int chunk_size)
{
	int	start;
	int	end;
	int	total;

	total = a->size;
	start = 0;
	while (start < total)
	{
		end = start + chunk_size - 1;
		if (end >= total)
			end = total - 1;
		push_chunk(a, b, start, end);
		start = end + 1;
	}
}

/**
 * @brief Calculate ceil(sqrt(total)) using integer arithmetic.
 * @param total Number of ranks to divide into chunks.
 * @return Smallest positive integer whose square is at least total.
 */
static int	get_chunk_size(int total)
{
	int	chunk_size;

	chunk_size = 1;
	while (chunk_size < total / chunk_size
		|| (chunk_size == total / chunk_size
			&& total % chunk_size != 0))
		chunk_size++;
	return (chunk_size);
}

/**
 * @brief Sort ranks by square-root-sized chunks, then restore them to A.
 * @param a Input and destination stack.
 * @param b Auxiliary stack used for chunk distribution.
 */
void	sort_medium(t_stack *a, t_stack *b)
{
	int	chunk_size;

	chunk_size = get_chunk_size(a->size);
	push_chunks_to_b(a, b, chunk_size);
	push_max_to_a(a, b);
}
