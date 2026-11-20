SRC = 

HEADER = get_next_line.h
HEADER_BONUS = get_next_line_bonus.h
CC = cc
FLAGS = -Wall -Wextra -Werror
NAME = libftprintf.a
OBJS = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	ar rcs $(NAME) $(OBJS)

%.o: %.c $(HEADER)
	$(CC) $(FLAGS) -c $< -o $@

clean:
	rm -rf $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
