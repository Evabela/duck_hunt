##
## EPITECH PROJECT, 2025
## Makefile
## File description:
## Makefile
##

SRC =	main.c \
	events.c \
	initialize_all.c \
	destroy_all.c \
	display_text.c \
	sprite.c

OBJ = 	$(SRC:.c=.o)

NAME = 	my_hunter

all:	$(NAME)

$(NAME):	$(OBJ)
	cd lib/ && $(MAKE)
	epiclang -o $(NAME) $(OBJ) -Llib -lmy -l csfml-graphics -l csfml-system

clean:
	rm -f $(OBJ)
	cd lib/ && $(MAKE) clean

debug:	$(OBJ)
	cd lib/ && $(MAKE)
	epiclang -o $(NAME) $(OBJ) -d -Llib -lmy -l csfml-graphics -l csfml-system
	gdb $(NAME)

fclean:	clean
	rm -f $(NAME)
	cd lib/ && $(MAKE) fclean

re:	fclean all

.PHONY:	fclean clean all
