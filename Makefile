##
## EPITECH PROJECT, 2025
## day12
## File description:
## day12
##

SRC =	my_ls.c

OBJ =	$(SRC:.c=.o)

NAME =	my_ls

all: $(OBJ) library
	epiclang -o $(NAME) $(OBJ) lib/my/libmy.a

library:
	$(MAKE) -C lib/my/ all

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)
	rm -f $(TEST)
	$(MAKE) -C lib/my/ fclean

re: fclean all