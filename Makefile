CC      ?= gcc
CFLAGS  ?= -std=c11 -O2 -Wall -Wextra -Wpedantic -IINCLUDE
B       := BUILD
LIB     := $(B)/libaddylib.a
EXE     := $(if $(findstring Windows,$(OS)),.exe,)
EXS     := $(patsubst EXAMPLES/%.c,$(B)/%$(EXE),$(wildcard EXAMPLES/*.c))

all: $(LIB) examples

$(B)/addylib.o: SRC/addylib.c INCLUDE/addylib.h
	$(CC) $(CFLAGS) -c $< -o $@

$(LIB): $(B)/addylib.o
	ar rcs $@ $^

examples: $(EXS)
$(B)/%$(EXE): EXAMPLES/%.c $(LIB)
	$(CC) $(CFLAGS) $< $(LIB) -o $@

$(B)/test_main$(EXE): TESTS/test_main.c $(LIB)
	$(CC) $(CFLAGS) $< $(LIB) -o $@

test: $(B)/test_main$(EXE)
	./$(B)/test_main$(EXE)

clean:
	rm -f $(B)/*.o $(B)/*.a $(B)/*.exe $(B)/demo.txt $(B)/test_main $(B)/hello $(B)/files

.PHONY: all examples test clean
