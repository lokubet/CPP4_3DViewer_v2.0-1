CC := g++
CPP_FLAGS := -Wall -Werror -Wextra -O2 -ftree-vectorize -std=c++17 -pedantic
COMP_FLAG := -c 
CPP_FLAGS_MEMORY_TEST := -fsanitize=leak -fsanitize=address -fsanitize=undefined \
	-fsanitize=unreachable -fno-sanitize-recover \
	-fstack-protector
TEST_FLAGS := -g --coverage -D_TESTS_FOR_PROJECT_=1

OS := $(shell uname -s)
TEST_LIBS := -lgtest -lgtest_main -pthread
OPEN := open

VALGRIND_FLAGS := --log-file="valgrind.txt" --track-origins=yes --trace-children=yes \
	 --leak-check=full --leak-resolution=med --track-fds=yes --tool=memcheck \
	 --show-leak-kinds=all -s

COMPILE_TARGET_TEST := tests/test_parser/test.cpp classes/factory.cpp classes/figure.cpp classes/transformMatrix.cpp matrix/s21_matrix.cpp

LINKING_TARGET_TEST := tests.o factory.o figure.o transformMatrix.o s21_matrix.o

NAME_TEST_EXE := test
NAME_OUTPUT := 3DViewer_2_0

ifeq ($(OS), Darwin)
	CC := g++
	NAME_OUTPUT := 3DViewer_2_0.app
endif

ifeq ($(OS), Linux)
	detected_Linux := $(shell cat /etc/issue | sed -n '1p' | awk '{print $$1}')

	ifeq ($(detected_Linux), Arch)
	TEST_LIBS += -lcheck -lgcov -lm -lpthread -lstdc++
	OPEN := xdg-open
	endif

	ifeq ($(detected_Linux), Ubuntu)
	TEST_LIBS += -lcheck -lgcov -lm -lsubunit -lpthread -lstdc++
	OPEN := xdg-open
	endif
endif

.PHONY := test gcov_report clean

all: clean gcov_report clang

install: uninstall clean
	mkdir build
	cd classes/viewer && qmake && make && mv $(NAME_OUTPUT) ../../build/
uninstall: clean
	rm -rf build/

test: 
	$(CC) $(CPP_FLAGS) $(TEST_FLAGS) $(COMPILE_TARGET_TEST) -o $(NAME_TEST_EXE) $(TEST_LIBS)
	./$(NAME_TEST_EXE)

gcov_report: test
	lcov -t "test" -o test.info -c -d . --rc geninfo_unexecuted_blocks=1 --ignore-errors mismatch,unused,inconsistent \
		--exclude c++/13/ --exclude gtest/ --exclude string_fortified.h \
		--exclude matrix/s21_matrix.cpp --exclude v1 --exclude /Applications/ --exclude tests/
	genhtml -o report test.info --ignore-errors inconsistent
	$(OPEN) report/index.html

dvi:
	@doxygen
	@open doxygen/html/index.html

dist:
	mkdir -p dist
	tar -czvf $(NAME_OUTPUT).tar Makefile Doxyfile ../README.md ./tests/* ./QtGifImage/* ./classes/* ./matrix/* ./models/*
	mv $(NAME_OUTPUT).tar dist/

QT_PROJECT_PATH := classes/viewer

clean:
	rm -f $(NAME_TEST_EXE)
	rm -rf build/ dist/ doxygen/ test.d*
	rm -f *.o *.a
	rm -rf report/ classes/build*
	rm -f *.gcda *.gcno *.info valgrind.txt
	rm -rf $(QT_PROJECT_PATH)/moc* $(QT_PROJECT_PATH)/Makefile $(QT_PROJECT_PATH)/ui* $(QT_PROJECT_PATH)/*.o

clang:
	cp ../materials/linters/.clang-format .
	clang-format -i **/**.cpp
	clang-format -i **/**.h
	rm -f .clang-format

clang_check:
	cp ../materials/linters/.clang-format .
	clang-format -n **/**.cpp
	clang-format -n **/**.h
	rm -f .clang-format	

valgrind: clean
	$(CC) $(CPP_FLAGS) $(TEST_FLAGS) $(COMPILE_TARGET_TEST) \
		 -o $(NAME_TEST_EXE) $(TEST_LIBS)
	CK_FORK=no valgrind $(VALGRIND_FLAGS) ./$(NAME_TEST_EXE)

cleanv:
	rm -rf test-s21_* $(NAME_TEST_EXE)

test_parser:
	$(CC) $(CPP_FLAGS) -o test_parser $(COMPILE_TARGET_TEST) $(TEST_FLAGS) $(TEST_LIBS)
	./test_parser

test_parser_clean: clean
	rm test_parser
