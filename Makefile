NAME = libftprintf.a 

CC = cc
AR = ar
CFLAGS = -Wall -Wextra -Werror
ARFLAGS := rcs

SRC =	ft_printf.c \
		srcs/my_print/m_putchar.c \
		srcs/my_print/m_putstr.c \
		srcs/m_putadr.c \
		srcs/m_puthexa.c \
		srcs/m_putnbr.c \
		srcs/m_putunnbr.c \
		srcs/parse.c \
		srcs/config_manager.c \
		srcs/utils.c \
		srcs/base_print/basex.c \
		srcs/base_print/basey.c \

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

