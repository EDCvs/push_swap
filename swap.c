#include "push_swap.h"

/*
@brief Swaps the values of the first 2 nodes
@return 1 if a swap is performed, 0 if no swap was performed.
*/
int	swap(t_stack_info *stack)
{
	int	temp;

	if (stack->list_size < 2)
		return (0);
	temp = stack->head->value;
	stack->head->value = stack->head->next->value;
	stack->head->next->value = temp;
	return (1);
}
/*
@brief swaps the first two elements of stack A,
and prints the corresponding instruction.
*/
void	sa(t_stack_info *stack_a)
{
	if (swap(stack_a))
		write(1, "sa\n", 3);
}
/*
@brief swaps the first two elements of stack b,
and prints the corresponding instruction.
*/
void	sb(t_stack_info *stack_b)
{
	if (swap(stack_b))
		write(1, "sb\n", 3);
}

void	ss(t_stack_info *stack_a, t_stack_info *stack_b)
{
	int	swapped_a;
	int	swapped_b;

	swapped_a = swap(stack_a);
	swapped_b = swap(stack_b);
	if (swapped_a || swapped_b)
		write(1, "ss\n", 3);
}
