/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   strategy.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ichimvis <ichimvis@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 00:00:00 by ichimvis          #+#    #+#             */
/*   Updated: 2026/12/22 14:52:32 by ichimvis         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

/**
 * @brief Return a forced strategy or choose one using disorder thresholds.
 * @param requested User-selected strategy, or STRATEGY_ADAPTIVE.
 * @param disorder Disorder in basis points, where 10000 represents 100 percent.
 * @return The concrete strategy that should sort the input.
 */
int	select_strategy(int requested, int disorder)
{
	if (requested != STRATEGY_ADAPTIVE)
		return (requested);
	if (disorder < 2000)
		return (STRATEGY_SIMPLE);
	if (disorder < 5000)
		return (STRATEGY_MEDIUM);
	return (STRATEGY_COMPLEX);
}
