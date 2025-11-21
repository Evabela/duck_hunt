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
	end_menu.c \
	sprite.c

OBJ = 	$(SRC:.c=.o)

CSFML =	-l csfml-graphics -l csfml-system -l csfml-audio

NAME = 	my_hunter

all:	$(NAME)

$(NAME):	$(OBJ)
	cd lib/ && $(MAKE)
	epiclang -o $(NAME) $(OBJ) -Llib -lmy $(CSFML)

clean:
	rm -f $(OBJ)
	cd lib/ && $(MAKE) clean

debug:	$(OBJ)
	cd lib/ && $(MAKE)
	epiclang -o $(NAME) $(OBJ) -d -Llib -lmy $(CSFML)
	gdb $(NAME)

fclean:	clean
	rm -f $(NAME)
	cd lib/ && $(MAKE) fclean

re:	fclean all

.PHONY:	fclean clean all
