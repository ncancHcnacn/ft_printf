NAME = libftprintf.a 

CC = cc
AR = ar
CFLAGS = -Wall -Wextra -Werror
ARFLAGS := rcs

SRC =	ft_printf.c \
		print_functions.c \
		print_functions2.c \

OBJ = $(SRC:.c=.o)

%.o:		%.c
			$(CC) $(CFLAGS) -c $< -o $@

$(NAME):	$(OBJ)
			$(AR) $(ARFLAGS) $(NAME) $(OBJ)

all: $(NAME)

clean:
	rm -rf $(OBJ)

fclean: clean
	rm -rf $(NAME)

re: fclean all

.PHONY: all clean fclean re
