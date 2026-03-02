CC      = gcc

CPPFLAGS=
CFLAGS  =-Wall -Wextra -fstrict-aliasing -std=c11 -O2 -g3 -MD -MP
LDFLAGS =
LDLIBS  =

OBJ     =\
		cc_atom.o \
		cc_atom_scatter.o \
		cc_except.o \
		cc_assert.o \
		cc_memory.o \
		cc_memchk.o \
		cc_allocator.o \

TST   	=\
		tst_cc_atom.o \
		tst_cc_except.o \
		tst_cc_memory.o \
		tst_cc_memchk.o \
		tst_cc_allocator.o \

TESTS  	=$(TST:.o=.out)

.PHONY: all test clean

all: test

test: $(TESTS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

tst_%.out: tst_%.o $(OBJ)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

cc_atom_scatter.o:
	./config.sh

DEPS = $(OBJ:.o=.d) $(TST:.o=.d)

-include $(DEPS)

clean:
	rm -f $(OBJ) $(TST) $(DEPS) *.out

gdb:
	gdb -x .gdbinit --args ./tst_cc_allocator.out
