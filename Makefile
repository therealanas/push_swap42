NAME = push_swap
NAME_BONUS = checker
CC = cc
CFLAGS = -Wall -Wextra -Werror

SRC = main.c ft_parse_args.c ft_atoi.c ft_split.c \
	  ft_check_number.c utils.c ft_check_duplicate.c \
	  ft_check_range.c ft_error.c ft_free_split.c \
	  ft_free_stack.c ft_lstnew.c ft_lstadd_back.c \
	  ft_disorder.c operations.c ft_sort.c ft_simple.c \
ft_benchmark.c ft_medium.c ft_complex.c

SRC_BONUS = checker_bonus.c checker_op_bonus.c \
	checker_utils_bonus.c disorder_bonus.c \
	ft_split_bonus.c helper2_bonus.c helper3_bonus.c \
	parse_bonus.c

OBJ = $(SRC:.c=.o)
OBJ_BONUS = $(SRC_BONUS:.c=.o)

all: $(NAME)

bonus: $(NAME_BONUS)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

$(NAME_BONUS): $(OBJ_BONUS)
	$(CC) $(CFLAGS) $(OBJ_BONUS) -o $(NAME_BONUS)

%.o: %.c push_swap.h
	$(CC) $(CFLAGS) -c $< -o $@

%_bonus.o: %_bonus.c checker_bonus.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(OBJ_BONUS)

fclean: clean
	rm -f $(NAME) $(NAME_BONUS)

re: fclean all

.PHONY: all clean fclean re bonus
