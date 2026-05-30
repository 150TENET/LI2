CFLAGS = -Wall -Wextra -pedantic -O1 -fsanitize=address -fno-omit-frame-pointer -g --coverage
LDFLAGS = -lcunit

SRC = main.c tabuleiro.c
OBJS = $(SRC:.c=.o)

TEST_SRC = testes.c tabuleiro.c
TEST_OBJ = $(TEST_SRC:.c=.o)

jogo: $(OBJS)
        $(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

testar: $(TEST_OBJ)
        $(CC) $(CFLAGS) -o testes $(TEST_OBJ) $(LDFLAGS)
        ./testes

coverage: testar
        gcov tabuleiro.c testes.c

clean:
        rm -f *.o jogo testes *.gcda *.gcno *.gcov





