##
## EPITECH PROJECT, 2026
## My_sudo
## File description:
## Makefile
##

NAME = my_sudo

SRC = main.c	\
	  usable_function/parsing.c

OBJ = $(SRC:.c=.o)

CFLAGS = -Wall -Wextra

LDFLAGS = -lcrypt

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) -o $(NAME) $(OBJ) $(LDFLAGS)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
