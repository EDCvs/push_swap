NAME = push_swap
CC = cc
CFLAGS = -Wall -Wextra -Werror
INCLUDES = -I.

COMMON = src/stack.c src/stack_order.c src/stack_moves.c src/parse.c \
	src/parse_input.c src/ops_swap.c src/ops_push.c \
	src/ops_rotate.c src/ops_reverse.c src/stats.c src/output.c \
	src/disorder.c src/strategy.c src/benchmark.c
MAIN = src/main.c src/sort.c src/sort_helpers.c src/sort_chunks.c \
	src/sort_simple.c src/sort_radix.c src/sort_tiny.c

all: $(NAME)

$(NAME): $(COMMON) $(MAIN) push_swap.h
	$(CC) $(CFLAGS) $(INCLUDES) $(COMMON) $(MAIN) -o $(NAME)

clean:
	rm -f *.o src/*.o

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re