##
## EPITECH PROJECT, 2026
## My_sudo
## File description:
## Makefile
##

NAME = my_sudo

SRC = main.c	\
	  usable_function/starter.c		\
	  usable_function/parsing.c		\
	  usable_function/find_line.c	\
	  usable_function/check_pass.c	\
	  usable_function/auth.c	\
	  usable_function/execute.c	\
	  usable_function/have_perm.c	\
	  usable_function/basic/str.c	\
	  usable_function/basic/str2.c	\
	  usable_function/basic/display.c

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

suid: $(NAME)
	sudo chown root:root $(NAME)
	sudo chmod u+s $(NAME)

.PHONY: all clean fclean re suid
