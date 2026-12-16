#include "push_swap.h"

/*
@brief Moves the first node to the end of the stack
*/
int rotate(t_stack_info *stack)
{
    t_node *temp_node;

    if (stack->list_size < 2)
        return 0;
    temp_node = stack->head;

    stack->head = temp_node->next;
    stack->head->prev = NULL;

    temp_node->next = NULL;
    temp_node->prev = stack->tail;
    stack->tail->next = temp_node;
    stack->tail = temp_node;
    return (1);
}