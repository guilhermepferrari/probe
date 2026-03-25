CC = gcc
CFLAGS = -Wall -Wextra -pedantic -std=c11 -g

TARGET = probe
OBJ = probe.o cli.o netprobe.o

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJ)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)

re: clean all

run: $(TARGET)
	./$(TARGET) tcp google.com:80
