CC      = gcc
CFLAGS  = -Wall -Wextra -fstrict-aliasing -std=c99 -O2 -MD -MP
LDFLAGS =

APP     = test.out
OBJ     = tst_cc_atom.o cc_atom.o cc_atom_scatter.o

$(APP): $(OBJ)
	$(CC) $(LDFLAGS) $(OBJ) -o $(APP)

-include $(OBJ:.o=.d)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(OBJ:.o=.d) $(APP)

cc_atom_scatter.o:
	./config.sh
