CC      = gcc
CFLAGS  = -Wall -Wextra -g -fsanitize=address,undefined
TARGET  = mysh
SRCS    = $(wildcard *.c)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRCS)

clean:
	rm -f $(TARGET)

.PHONY: clean