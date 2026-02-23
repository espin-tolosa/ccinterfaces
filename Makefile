CC      = gcc
CFLAGS  = -Wall -Wextra -fstrict-aliasing -std=c99 -O2 -MD -MP
LDFLAGS =

APP     = test.out
OBJ     = tst_cc_atom.o cc_atom.o cc_atom_scatter.o 	\
		  tst_cc_except.o cc_except.o cc_assert.o		\

$(APP): $(OBJ)
	$(CC) $(LDFLAGS) $(OBJ) -o $(APP)

-include $(OBJ:.o=.d)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(OBJ:.o=.d) $(APP)

cc_atom_scatter.o:
	./config.sh

test:$(OBJ)
	$(CC) tst_cc_atom.o cc_atom.o cc_atom_scatter.o -o tst_cc_atom
	$(CC) tst_cc_except.o cc_except.o cc_assert.o -o tst_cc_except
	./tst_cc_atom
	./tst_cc_except
