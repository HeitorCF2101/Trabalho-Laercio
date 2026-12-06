CC = gcc
CFLAGS = -Wall -Wextra -Werror
CPPFLAGS = -I.

BIN_DIR = bin
TARGET = app
OBJECTS = $(BIN_DIR)/main.o $(BIN_DIR)/fileFunctions.o $(BIN_DIR)/contarRegistrosAtivos.o

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) $^ -o $@

$(BIN_DIR):
	mkdir -p $@

$(BIN_DIR)/main.o: main.c include/fileFunction.h include/tipos.h | $(BIN_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(BIN_DIR)/fileFunctions.o: src/fileFunctions.c include/fileFunction.h include/tipos.h | $(BIN_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(BIN_DIR)/contarRegistrosAtivos.o: src/contarRegistrosAtivos.c include/contarRegistrosAtivos.h include/tipos.h | $(BIN_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(TARGET) $(OBJECTS)

