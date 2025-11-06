##
## EPITECH PROJECT, 2025
## day12
## File description:
## day12
##

SRC =	my_ls.c	\
	src/ls_args.c	\
	src/ls_display.c	\
	src/ls_flags.c	\
	src/ls_helpers.c	\
	src/ls_flags2.c	\
	src/ls_sort.c	\
	src/ls_flags3.c	\

OBJ =	my_ls.o	\
	ls_args.o	\
	ls_display.o	\
	ls_flags.o	\
	ls_helpers.o	\
	ls_flags2.o	\
	ls_sort.o	\
	ls_flags3.o	\

NAME =	my_ls

all: library $(OBJ)
	epiclang -o $(NAME) $(OBJ) lib/my/libmy.a -Iinclude

library:
	$(MAKE) -C lib/my/ all

$(OBJ): $(SRC)
	epiclang -c $(SRC) -Iinclude

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)
	$(MAKE) -C lib/my/ fclean

re: fclean all