SRC=$(wildcard *.c) 
OBJ=$(SRC:.c=.o)
BIN=progress_bar

%.o:%.c 
	gcc -c $<

$(BIN):$(OBJ)
	gcc -o $@ $^

.PHONY:
clean:
	rm -f $(BIN) $(OBJ)