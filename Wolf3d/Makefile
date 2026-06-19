##
## EPITECH PROJECT, 2026
## Wolf3d
## File description:
## Wolf3d
##

SRC_DIR	=	src
SRC	=	$(shell find $(SRC_DIR) -name "*.c")
OBJ	=	$(SRC:.c=.o)

CC	=	epiclang
CFLAGS	=	-I./include -g -g3 -ggdb -W -Wall -Wextra
LDFLAGS	=	-lcsfml-graphics -lcsfml-system -lcsfml-window -lcsfml-audio -lm

NAME	=	wolf3d

all:	$(NAME)

$(NAME):	$(OBJ)
	$(CC) $(OBJ) -o $(NAME) $(LDFLAGS)

%.o:	%.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)
	rm -f *~

fclean:	clean
	rm -f $(NAME)

re:	fclean all