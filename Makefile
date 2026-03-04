

CC = cc

CFLAGS = -Wall -Wextra -Werror -g

AR = ar

ARFLAGS = rcs

RMFLAGS = rm -f

NAME = libftprintf.a

SOURCES = $(wildcard *.c)
OBJECTS = $(SOURCES:.c=.o)

all: $(NAME)

$(NAME): $(OBJECTS) 
	$(AR) $(ARFLAGS) $(NAME) $(OBJECTS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RMFLAGS) $(OBJECTS)

fclean: clean
	$(RMFLAGS) $(NAME)

re: fclean all

.PHONY: all clean fclean re
