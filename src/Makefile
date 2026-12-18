CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror
GCOV = gcov
GCOVR = python3 -m gcovr
CHECK_CFLAGS := $(shell pkg-config --cflags check 2>/dev/null)
CHECK_LIBS := $(shell pkg-config --libs check 2>/dev/null)

ifeq ($(shell uname -s),Darwin)
# On macOS /usr/bin/gcc is Clang. Use Homebrew GCC and its matching gcov.
GCC_PATH := $(lastword $(sort $(wildcard /opt/homebrew/bin/gcc-[0-9]* /usr/local/bin/gcc-[0-9]*)))
ifneq ($(GCC_PATH),)
CC = $(GCC_PATH)
GCOV = $(subst gcc-,gcov-,$(CC))
CFLAGS += -mmacosx-version-min=15.0
endif
ifeq ($(CHECK_LIBS),)
CHECK_PREFIX := $(firstword $(wildcard /opt/homebrew/opt/check /usr/local/opt/check))
CHECK_CFLAGS = -I$(CHECK_PREFIX)/include
CHECK_LIBS = -L$(CHECK_PREFIX)/lib -lcheck
endif
endif
ifeq ($(CHECK_LIBS),)
CHECK_LIBS = -lcheck -lsubunit -pthread -lrt
endif

SOURCES = $(wildcard s21_*.c)
HEADERS = s21_matrix.h s21_internal.h
OBJECTS = $(SOURCES:%.c=build/%.o)
TESTS = $(wildcard tests/*.c)
TEST_FLAGS = -I. $(CHECK_CFLAGS)
LIBS = $(CHECK_LIBS) -lm

.PHONY: all clean test gcov_report
all: s21_matrix.a

s21_matrix.a: $(OBJECTS)
	$(AR) rcs $@ $^

build/%.o: %.c $(HEADERS) Makefile | build
	$(CC) $(CFLAGS) -c $< -o $@

build:
	mkdir -p $@

build/test: $(TESTS) tests/tests.h s21_matrix.a | build
	$(CC) $(CFLAGS) $(TEST_FLAGS) $(TESTS) s21_matrix.a $(LIBS) -o $@

test: build/test
	./build/test

gcov_report: | build
	rm -rf build/coverage report
	mkdir -p build/coverage report
	$(CC) $(CFLAGS) $(TEST_FLAGS) --coverage -O0 $(SOURCES) $(TESTS) $(LIBS) -o build/coverage/test
	CK_FORK=no ./build/coverage/test
	$(GCOVR) --gcov-executable $(GCOV) --filter 's21_.*\.c$$' --print-summary --html-details report/index.html build/coverage

clean:
	rm -rf build report s21_matrix.a
