NAME = libftprintf.a

CC = cc
CFLAGS = -Wall -Wextra -Werror

AR = ar
ARFLAGS = rcs

SRCS = src/ft_printf.c \
	src/ft_putcharfd.c \
	src/ft_putnbrfd.c \
	src/ft_putstrfd.c \
	src/put_addrs.c \
	src/put_arg.c \
	src/put_dec.c \
	src/put_lowhex.c \
	src/put_unsgn_dec.c \
	src/put_uphex.c

OBJS = $(SRCS:.c=.o)

TEST_SRCS = tests/test_ft_printf.c \
	tests/test_helpers.c \
	tests/test_cases1.c \
	tests/test_cases2.c
TEST_BIN = test_ft_printf

all: $(NAME)

$(NAME): $(OBJS)
	$(AR) $(ARFLAGS) $(NAME) $(OBJS)

%.o: %.c ft_printf.h
	$(CC) $(CFLAGS) -c $< -o $@

test: $(NAME) $(TEST_BIN)
	./$(TEST_BIN)

$(TEST_BIN): $(TEST_SRCS) $(NAME) ft_printf.h tests/test_helpers.h
	$(CC) $(CFLAGS) $(TEST_SRCS) $(NAME) -o $(TEST_BIN)

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME) $(TEST_BIN)

re: fclean all

.PHONY: all clean fclean re test
