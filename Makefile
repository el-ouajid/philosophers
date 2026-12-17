NAME = philosophers
CC = cc
CFLAGS = -Wall -Wextra -Werror
SRCS = philosophers.c parsing.c ft_atoi.c cleanup.c
OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all