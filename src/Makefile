CC = gcc
FLAGS = -Wall -Wextra -Werror -std=c11 
TEST_FLAGS = -fprofile-arcs -ftest-coverage
CHECK_FLAGS = -lcheck -lpthread

ifeq ($(shell uname), Darwin)
    FLAGS += -I /usr/local/include
    OPEN_HTML = open
else
    CHECK_FLAGS += -lrt -lsubunit -lm
    OPEN_HTML = xdg-open
endif

%.o: %.c %.h
	$(CC) $(FLAGS) -c $< -o $@

all: clean s21_matrix.a test gcov_report

s21_matrix.a: s21_matrix.c
	$(CC) $(FLAGS) -c s21_matrix.c
	ar -rcs $@ s21_matrix.o

test: clean s21_matrix.a tests/*.c tests/*.h
	$(CC) $(FLAGS) $(TEST_FLAGS) -c tests/*.c *.c
	$(CC) $(FLAGS) $(TEST_FLAGS) -L. s21_matrix.a *.o -o test $(CHECK_FLAGS)
	./test

gcov_report: clean test
	lcov -t "test" -o gcov_tests.info -c -d .
	genhtml -o report gcov_tests.info
	$(OPEN_HTML) report/index.html

clean:
	rm -f *.o *.a *.gcno *.gcda *.info test .clang-format
	rm -rf report

clang:
	cp ../materials/linters/.clang-format .
	clang-format -i *.c *.h */*.c */*.h 
	rm -f .clang-format

clang_check:
	cp ../materials/linters/.clang-format .
	clang-format -n *.c *.h */*.c */*.h
	rm -f .clang-format

rebuild: clean all

.PHONY: all clean clang clang_check rebuild
