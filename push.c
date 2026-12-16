#include "push_swap.h"

/*
@return 1 if a node was transferred, 0 if the source stack was empty.
@brief moves the first node of the source stack
to the top of the destination stack.

@details When the source stack only contains 1 node, once that node is removed,
both source head and tail becomes NULL.

When the destination stack is empty, the transferred node becomes both
the head and the tail.

*/
int push(t_stack_info *src, t_stack_info *dst)
{
    t_node *temp_node;

    if (!src->head)
        return 0;
    temp_node = src->head;
    src->head = temp_node->next;

    if (src->head)
        src->head->prev = NULL;
    else
        src->tail = NULL;

    src->list_size--;
    temp_node->prev = NULL;
    temp_node->next = dst->head;

    if (dst->head)
        dst->head->prev = temp_node;
    else
        dst->tail = temp_node;
    dst->head = temp_node;
    dst->list_size++;
    return (1);
}
/*
@brief moves the first element of stack B to stack A
*/
void pa(t_stack_info *stack_a, t_stack_info *stack_b)
{
    if (push(stack_b, stack_a))
        write(1, "pa\n", 3);
}

/*
@brief moves the first element of stack A to stack B

*/
void pa(t_stack_info *stack_a, t_stack_info *stack_b)
{
    if (push(stack_a, stack_b))
        write(1, "pb\n", 3);
}
