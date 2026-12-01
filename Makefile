##
## EPITECH PROJECT, 2026
## My_sudo
## File description:
## Makefile
##

NAME = my_sudo

SRC = main.c	\
	  src/args.c	\
	  src/caller.c	\
	  src/password.c	\
	  src/sudoers.c	\
	  src/target.c	\
	  src/run.c	\
	  src/free.c	\
	  src/utils/file.c	\
	  src/utils/split.c	\
	  src/utils/str.c	\
	  src/utils/str2.c	\
	  src/utils/display.c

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
