CC = clang
CFLAGS = -fsanitize=signed-integer-overflow -fsanitize=undefined -ggdb3 -O0 -std=c11 -Wall -Werror -Wextra -Wno-sign-compare -Wno-unused-parameter -Wno-unused-variable -Wshadow
LDLIBS = -lm

budgetbit: main.c
	$(CC) $(CFLAGS) -o budgetbit main.c $(LDLIBS)

clean:
	rm -f budgetbit *.o
