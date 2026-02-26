CC      = gcc
CFLAGS  =-Wall -Wextra -fstrict-aliasing -std=c99 -O2 -MD -MP
LDFLAGS =

APP     = test.out

OBJ     = tst_cc_atom.o cc_atom.o cc_atom_scatter.o 	\
		  tst_cc_except.o cc_except.o cc_assert.o		\
		  tst_cc_memory.o cc_memory.o                   \

$(APP): $(OBJ)
	$(CC) $(LDFLAGS) $(OBJ) -o $(APP)

-include $(OBJ:.o=.d)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(OBJ:.o=.d) $(APP) *.out

cc_atom_scatter.o:
	./config.sh

test:$(OBJ)
	$(CC) tst_cc_atom.o   cc_atom.o   cc_atom_scatter.o         -o tst_cc_atom
	$(CC) tst_cc_except.o cc_except.o cc_assert.o               -o tst_cc_except
	$(CC) tst_cc_memory.o cc_memory.o cc_assert.o cc_except.o   -o tst_cc_memory
	./tst_cc_atom.out
	./tst_cc_except.out
	./tst_cc_memory.out
