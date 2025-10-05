NAME = pipex
NAME_BONUS = pipex_bonus
CC = cc
CFLAGS = -Wall -Wextra -Werror
RM = rm -f

SRCS = pipex.c help_func.c
OBJS = $(SRCS:.c=.o)
BON_SRCS = pipex_bonus.c help_help_func_bonus.c help_func_bonus.c get_next_line/get_next_line.c get_next_line/get_next_line_utils.c
BON_OBJS = $(BON_SRCS:.c=.o)

LIBFT_DIR = libft
LIBFT = $(LIBFT_DIR)/libft.a

INCLUDES = -I -I$(LIBFT_DIR)

all: $(NAME)
bonus: $(NAME_BONUS)

$(NAME_BONUS): $(BON_OBJS) $(LIBFT)
	$(CC) $(CFLAGS) $(BON_OBJS) $(LIBFT) $(INCLUDES) -o $(NAME_BONUS)

$(NAME): $(OBJS) $(LIBFT)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) $(INCLUDES) -o $(NAME)

$(LIBFT):
	$(MAKE) all -C $(LIBFT_DIR)

%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	$(RM) $(OBJS) $(BON_OBJS)
	$(MAKE) clean -C $(LIBFT_DIR)

fclean: clean
	$(RM) $(NAME) $(NAME_BONUS)
	$(MAKE) fclean -C $(LIBFT_DIR)

re: fclean all

.PHONY: all clean fclean re bonus