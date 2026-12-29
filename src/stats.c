/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stats.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ichimvis <ichimvis@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 00:00:00 by ichimvis          #+#    #+#             */
/*   Updated: 2026/12/29 09:12:44 by ichimvis         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

/**
 * @brief Map a two- or three-character operation name to its counter slot.
 * @param name Operation name, such as "pb" or "rrr".
 * @return Index in the eleven-entry operation counter array.
 */
static int	operation_index(char *name)
{
	if (name[0] == 's')
	{
		if (name[1] == 's')
			return (2);
		return (name[1] - 'a');
	}
	if (name[0] == 'p')
		return (name[1] - 'a' + 3);
	if (name[1] == 'a')
		return (5);
	if (name[1] == 'b')
		return (6);
	if (name[2] == '\0')
		return (7);
	if (name[2] == 'r')
		return (10);
	if (name[2] == 'a')
		return (8);
	return (9);
}

/**
 * @brief Reset the total operation count and all per-operation counters.
 * @param stats Statistics structure to clear.
 */
void	stats_init(t_stats *stats)
{
	int	i;

	stats->total = 0;
	i = 0;
	while (i < 11)
	{
		stats->counts[i] = 0;
		i++;
	}
}
/*
stats->suppress_output = 0;
*/

/**
 * @brief Add one emitted operation to its counter and the overall total.
 * @param stats Statistics structure to update.
 * @param name Operation name to count.
 */
void	record_operation(t_stats *stats, char *name)
{
	int	index;

	index = operation_index(name);
	stats->total++;
	stats->counts[index]++;
}
