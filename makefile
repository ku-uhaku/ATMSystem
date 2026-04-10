CC := gcc
CFLAGS := -Wall -Wextra -Werror -Iinclude
LDFLAGS := -lsqlite3

TARGET := atm
SRC := $(wildcard main.c src/*.c src/*/*.c)
OBJ := $(SRC:.c=.o)

.PHONY: all clean fclean re

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $(TARGET) $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(TARGET)

re: fclean all
