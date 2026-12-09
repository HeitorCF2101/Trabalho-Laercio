CFLAGS = -Wall -Wextra -Werror
CPPFLAGS = -I.

BIN_DIR = bin
SOURCES = main.c src/fileFunctions.c src/contarRegistrosAtivos.c src/funcaoValidarData.c src/funcoesListagem.c src/funcoesArthur.c
HEADERS = $(wildcard include/*.h)
PLATFORM ?= $(if $(filter Windows_NT,$(OS)),windows,linux)

ifeq ($(OS),Windows_NT)
MKDIR = if not exist "$(@D)" mkdir "$(@D)"
RM = del /Q /F
COPY_DIR = xcopy /E /I /Y dados "$(@D)\dados"
else
MKDIR = mkdir -p "$(@D)"
RM = rm -f
COPY_DIR = cp -r dados "$(@D)"
endif

ifeq ($(PLATFORM),windows)
ifeq ($(OS),Windows_NT)
CC = gcc
else
CC = x86_64-w64-mingw32-gcc
endif
EXE_EXT = .exe
else ifeq ($(PLATFORM),linux)
CC = gcc
EXE_EXT =
else
$(error PLATFORM deve ser linux ou windows)
endif

TARGET = $(BIN_DIR)/$(PLATFORM)/app$(EXE_EXT)
OBJECTS = $(patsubst %.c,$(BIN_DIR)/$(PLATFORM)/%.o,$(SOURCES))

.PHONY: all linux windows clean

all: $(TARGET)

linux:
	$(MAKE) PLATFORM=linux all

windows:
	$(MAKE) PLATFORM=windows all

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) $^ -o $@
	$(COPY_DIR)

$(BIN_DIR)/$(PLATFORM)/%.o: %.c $(HEADERS)
	$(MKDIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(TARGET) $(OBJECTS)

