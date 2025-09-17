TEST = all_tests
CC=gcc
CFLAGS=-std=c11 -Wall -Werror
LIBS=-lpthread -lncurses

# PREFIX ?= $(shell pwd)
# BINDIR = $(PREFIX)/build
BINDIR = build

DISTNAME = tetris-1.0

.PHONY: dvi dist install uninstall gcov_report test valgrind clean

all: install

#-----RUN INSTALLATION-----#
install: libtetris.a front.o
	$(CC) $(CFLAGS) $(BINDIR)/front.o main.c -L$(BINDIR) -ltetris -o tetris $(LIBS)
	touch score.txt
	mv score.txt $(BINDIR)/ && mv tetris $(BINDIR)/

uninstall:
	rm -rf $(BINDIR)

#-----RUN GCOV REPORT-----#
gcov_report: CFLAGS += --coverage -Wno-format-security
gcov_report: clean test
	./tests
	lcov -t "$(TEST)" -o $(TEST).info -c -d .
	genhtml -o report $(TEST).info
	rm -rf *.gcno *.info *.gcda *.o score.txt

#-----GENERATE DOCUMENTATION .pfd-----#
dvi: dvi/documentation.tex
	pdflatex -output-directory=dvi dvi/documentation.tex

#-----CREATE DISTRIBUTION .tar.gz-----#
dist:
	rm -rf $(DISTNAME).tar.gz
	tar czf $(DISTNAME).tar.gz \
		--exclude='.*o' \
		--exclude='build' \
		--exclude='report' \
		--exclude='tests' \
		Makefile \
		main.c \
		brick_game \
		gui \
		dvi \
		docs \
		diagramma.pdf
	@echo "Distribution file created: $(DISTNAME).tar.gz"

#-----RUN UNIT TESTS-----#
test: LIBS += -lcheck -lm -lsubunit
test: tests.o libtetris.a
	$(CC) $(CFLAGS) $(BINDIR)/tests.o -L$(BINDIR) -ltetris -o tests $(LIBS)

#-----CREATE STATIC LIBRARY-----#
libtetris.a: fsm.o back_helper.o back.o
	ar rcs libtetris.a $^
	mkdir -p $(BINDIR) && mv *.o $(BINDIR)/ && mv *.a $(BINDIR)/

#-----COMPILE OBJECT FILES-----#
fsm.o: brick_game/tetris/fsm.c brick_game/tetris/fsm.h brick_game/tetris/backend.h brick_game/tetris/include/defines.h
	$(CC) -c $(CFLAGS) brick_game/tetris/fsm.c -o $@ 

front.o: gui/cli/frontend.c gui/cli/frontend.h
	$(CC) -c $(CFLAGS) gui/cli/frontend.c -o $@
	mv front.o $(BINDIR)/

back.o: brick_game/tetris/backend.c brick_game/tetris/backend.h
	$(CC) -c $(CFLAGS) brick_game/tetris/backend.c -o $@

back_helper.o: brick_game/tetris/helpers/backend_helper.c brick_game/tetris/helpers/backend_helper.h brick_game/tetris/fsm.h
	$(CC) -c $(CFLAGS) brick_game/tetris/helpers/backend_helper.c -o $@

tests.o: brick_game/tetris/tests/test.c
	$(CC) -c $(CFLAGS) brick_game/tetris/tests/test.c -o $@

#-----RUN VALGRIND MEMORY CHECK-----#
valgrind: test
	valgrind ./tests

#-----RUN CLANG TEST-----#
clang:
	clang-format-18 -n brick_game/tetris/include/*.h
	clang-format-18 -n brick_game/tetris/tests/*.c 
	clang-format-18 -n brick_game/tetris/helpers/*.c 
	clang-format-18 -n brick_game/tetris/helpers/*.h 
	clang-format-18 -n brick_game/tetris/*.c
	clang-format-18 -n brick_game/tetris/*.h
	clang-format-18 -n gui/cli/*.c
	clang-format-18 -n gui/cli/*.h
	clang-format-18 -n main.c

#-----CLEAN ALL GENERATED FILES-----#
clean:
	rm -rf *.o tetris tests *.gcno *.info *.gcda report dvi/*.out dvi/*.aux dvi/*.log dvi/*.pdf *.a $(BINDIR)/*.o $(BINDIR)/*.a $(DISTNAME).tar.gz score.txt