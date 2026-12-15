#include "push_swap.h"

/*
@brief Initializes an empty stack.
*/
void	stack_init(t_stack_info *stack)
{
	stack->head = NULL;
	stack->tail = NULL;
	stack->list_size = 0;
}

/*
@brief Allocates and initializes a new stack node.
@return A pointer to the new node, or NULL on failure.
@param Takes in a int value.
*/
t_node	*create_node(int value)
{
	t_node	*node;

	node = malloc(sizeof(t_node));
	if (!node)
		return (NULL);
	node->value = value;
	node->next = NULL;
	node->prev = NULL;
	return (node);
}

/*
@brief Appends a new node to the end of the stack.
*/
void	stack_add_back(t_stack_info *stack, t_node *node)
{
	if (!stack->head)
		stack->head = node;
	else
	{
		stack->tail->next = node;
		node->prev = stack->tail;
	}
	stack->tail = node;
	stack->list_size++;
}

/*
@brief Frees all nodes and resets the stack.
@description
*/
void	stack_clear(t_stack_info *stack)
{
	t_node	*current;
	t_node	*next;

	current = stack->head;
	while (current)
	{
		next = current->next;
		free(current);
		current = next;
	}
	stack_init(stack);
}
