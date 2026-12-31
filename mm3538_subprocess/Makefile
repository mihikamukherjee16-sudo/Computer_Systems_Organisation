CC = gcc
CFLAGS = -Wall -Wpedantic -fsanitize=address,undefined -Wshadow -Wformat=2 -Wconversion -std=c23 -g -D_GNU_SOURCE

OBJS = runner.o subprocess.o

all: runner

runner: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f *.o runner
