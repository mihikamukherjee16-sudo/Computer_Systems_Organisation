CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -Wshadow -Wformat=2 -std=c23 -fsanitize=address,undefined

OBJS = runner.o logic.o hash_table.o

all: runner

runner: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f *.o example-tests/*.o tests/*.o runner

# (To run example tests): rv python3 test_parser.py example-tests.txt
# (To run your tests): rv python3 test_parser.py tests.txt
