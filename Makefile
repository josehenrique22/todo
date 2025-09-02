CC = gcc
SRC = main.c
CFLAGS = -Wall -Werror 
OUT = -o
BIN = program

all: $(BIN)

$(BIN): $(SRC)
	@echo "Compilando..."
	@$(CC) $(CFLAGS) $(SRC) $(OUT) $(BIN)

run: $(BIN)
	@echo "Executando..."
	@./$(BIN)

clean:
	@echo "Limpando..."
	@rm -f $(BIN)

.PHONY: all run clean