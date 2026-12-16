#include "push_swap.h"
#include <stdio.h>

static void	print_stack(t_stack_info *stack, char name)
{
	t_node	*current;

	current = stack->head;
	printf("\nStack %c: \n", name);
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

// int	main(int argc, char **argv)
// {
// 	t_stack_info	stack_a;
// 	t_stack_info stack_b;

// 	// t_args arguments;
// 	// t_algorithm algo;
// 	// // Parse arguments
// 	// parse_arguments(&arguments);
// 	// // Select algorithm
// 	// select_algorithm(&arguments, &algo);
// 	// // Sort
// 	// push_swap(&arguments, &algo);
// 	// // print bench
// 	// // ....
// 	if (argc < 2)
// 		return (0);
// 	stack_init(&stack_a);
// 	stack_init(&stack_b);
// 	if (!parse_args(argc, argv, &stack_a))
// 	{
// 		stack_clear(&stack_a);
// 		printf("Error\n");
// 		return (1);
// 	}
// 	print_stack(&stack_a, 'A');
// 	print_stack(&stack_b, 'B');
// 	stack_clear(&stack_a);
// 	return (0);
// }

int	main(int argc, char **argv)
{
	t_stack_info	stack_a;
	t_stack_info	stack_b;

	if (argc < 2)
		return (0);
	stack_init(&stack_a);
	if (!parse_args(argc, argv, &stack_a))
	{
		stack_clear(&stack_a);
		write(2, "Error\n", 6);
		return (1);
	}
	print_stack(&stack_a, 'A');

	stack_init(&stack_b);
	stack_add_back(&stack_b, create_node(8));
	stack_add_back(&stack_b, create_node(4));
	stack_add_back(&stack_b, create_node(5));

	print_stack(&stack_a, 'A');
	print_stack(&stack_b, 'B');

	ss(&stack_a, &stack_b);

	print_stack(&stack_a, 'A');
	print_stack(&stack_b, 'B');

	stack_clear(&stack_b);

	print_stack(&stack_a, 'A');
	stack_clear(&stack_a);
	return (0);
}
