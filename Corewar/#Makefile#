##
## EPITECH PROJECT, 2026
## Makefile
## File description:
## Makefile
##

SRC = 	main.c \
	  	op.c \
	  	op_tabs.c \
	  	process.c \
	  	vm.c \
	  	header.c \
	  	my_atoi.c \
	  	my_strcmp.c \
	  	my_strlen.c \
	  	my_strcpy.c \
	  	parse.c \
	  	print_info.c \
	  	set_address.c \
	  	skip.c \
		printf/my_putchar.c            \
		printf/my_putstr.c             \
        printf/my_putchar_len.c        \
		printf/my_putstrlen.c          \
        printf/my_putchar_per.c         \
        printf/my_put_nbrlen.c         \
        printf/my_put_float.c          \
		printf/my_put_nbr_u.c          \
        printf/my_put_nbr_o.c          \
        printf/my_put_nbr_x.c          \
        printf/my_put_nbr_xmaj.c       \
        printf/my_put_nbr_e.c          \
        printf/my_put_nbr_emaj.c       \
        printf/my_count_n.c            \
        printf/call_my_put_float.c     \
        printf/call_my_put_nbr_o.c     \
        printf/call_my_put_nbr_u.c     \
		printf/call_my_put_nbr_x.c     \
		printf/call_my_put_nbr_xmaj.c  \
		printf/call_my_put_nbr_e.c     \
		printf/call_my_put_nbr_emaj.c  \
		printf/call_my_put_nbrlen.c    \
		printf/struct_pf.c             \


OBJ = $(SRC:.c=.o)

NAME = corewar

CFLAGS = -Wall -Wextra -I./include

all: $(NAME)

$(NAME): $(OBJ)
	clang -o $(NAME) $(OBJ) $(CFLAGS)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all