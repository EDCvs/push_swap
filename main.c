#include "push_swap.h"
#include <stdio.h>

static void print_stack(t_stack_info *stack)
{
    t_node *current;

    current = stack->head;
    printf("Stack A: \n");
    while (current)
    {
        printf("%zd \n", current->value);
        current = current->next;
    }
    printf("\nStack size: %zu\n", stack->list_size);
    if (stack->head)
    {
        printf("Head: %zd\n", stack->head->value);
        printf("Tail: %zd\n", stack->tail->value);
    }

}

int main(int argc, char *argv[])
{
    // t_args arguments;
    // t_algorithm algo;
    // // Parse arguments
    // parse_arguments(&arguments);

    // // Select algorithm
    // select_algorithm(&arguments, &algo);

    // // Sort
    // push_swap(&arguments, &algo);

    // // print bench
    // // ....

    t_stack_info stack_a;
    t_node *node;
    int i;

    stack_init(&stack_a);
    i = 1;
    while (i < argc)
    {
        node = create_node(atoi(argv[i]));
        if (!node)
        {
            stack_clear(&stack_a);
            return (1);
        }
        stack_add_back(&stack_a, node);
        i++;
    }
    print_stack(&stack_a);
    stack_clear(&stack_a);
    return (0);
}
