/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ichimvis <ichimvis@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 12:02:37 by ichimvis          #+#    #+#             */
/*   Updated: 2026/12/15 15:28:42 by ichimvis         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdbool.h>
# include <unistd.h>
# include <limits.h>
# include "libft/libft.h"


typedef struct s_value_node // doubly linked list
{
	struct s_value_node *next;
	struct s_value_node *prev;
	ssize_t value;
}	t_node;

typedef struct s_stack_info // stack structure
{
	t_node *head;
	t_node *tail;
	size_t list_size;
}	t_stack_info;

//stack functions
t_node *create_node(int value);
void	stack_init(t_stack_info *stack);
t_node	*create_node(int value);
void	stack_add_back(t_stack_info *stack, t_node *node);
void	stack_clear(t_stack_info *stack);

//Parse arguments functions
int parse_int(const char *str, int *value);
int has_duplicates(t_stack_info *stack, int value);
int parse_args(int argc, char **argv, t_stack_info *stack);


#endif
