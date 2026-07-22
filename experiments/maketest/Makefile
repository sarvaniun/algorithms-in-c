CC = gcc
CFLAGS = -Wall -Wextra -g
SRC = main.c math_utils.c 
OBJ = ${SRC:.c=.o}
TARGET = myprogram

.PHONY: all run 

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^  

%.o: %.c 
	$(CC) $(CFLAGS) -c $^ -o $@

run: $(TARGET)
	./$(TARGET)
