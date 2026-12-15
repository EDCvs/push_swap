#include "push_swap.h"

/*
@return 1 if valid, 0 if invalid.
*/
int parse_int(const char *str, int *value)
{

}

/*
@brief traveses through the stack to find an existing value.
@return 1 if a duplicate exists, otherwise 0.
*/
int has_duplicates(t_stack_info *stack, int value)
{
    t_node *current;

    current = stack->head;
    while (current)
    {
        if (current->value == value)
            return 1;
        current = current->next;
    }
    return 0;
}
int parse_args(int argc, char **argv, t_stack_info *stack);
