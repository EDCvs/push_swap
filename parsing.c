#include "push_swap.h"

/*
@return 1 if valid, 0 if invalid.
@brief converts a string into an integer
while validating for invalid characters and
integer overflow.

@details Since it returns a 1 or a 0, parse_int()
will need to distinguish between a '0' and a failing
to convert "hello". Instead, it returns the success 
status and store the converted integer through the 
pointer value.
*/
int	parse_int(const char *str, int *value)
{
	long long	num;
	int			sign;

	num = 0;
	sign = 1;

	if (*str == '-' || *str == '+')
	{
		if (*str == '-')
			sign = -1;
		str++;
	}
	if (!str || !*str)
		return (0);
    while (*str)
    {
        if (*str < '0' || *str > '9')
            return 0;
        num = num * 10 + (*str - '0');
        if (num * sign > INT_MAX || num * sign < INT_MIN)
            return 0;
        str++;
    }
    *value = (int)(num * sign);
    return (1);
}

/*
@brief traveses through the stack to find an existing value.
@return 1 if a duplicate exists, otherwise 0.
*/
int	has_duplicate(t_stack_info *stack, int checkValue)
{
	t_node	*current;

	current = stack->head;
	while (current)
	{
		if (current->value == checkValue)
			return (1);
		current = current->next;
	}
	return (0);
}
/*
@return 1 on success, 0 on failure.
*brief valides argument, AND constructs the stack
*/
int	parse_args(int argc, char **argv, t_stack_info *stack)
{
    int i;
    int value;
    t_node *node;

    i = 1;
    while (i < argc)
    {
        if (!parse_int(argv[i], &value))
            return 0;
        if (has_duplicate(stack, value))
            return 0;
        node = create_node(value);
        if (!node)
            return 0; 
        stack_add_back(stack, node);
        i++;
    }
    return 1;
}
