CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -O2
CPPFLAGS += -Isrc
TARGET = init-task
ifeq ($(OS),Windows_NT)
TARGET = init-task.exe
endif

.PHONY: all test clean
all: $(TARGET)
$(TARGET): src/main.c src/tarefas.c src/portabilidade.c src/tarefas.h src/portabilidade.h
	$(CC) $(CPPFLAGS) $(CFLAGS) src/main.c src/tarefas.c src/portabilidade.c $(LDFLAGS) -o $@
build/test_tarefas: tests/test_tarefas.c src/tarefas.c src/portabilidade.c src/tarefas.h src/portabilidade.h
	mkdir -p build
	$(CC) $(CPPFLAGS) $(CFLAGS) tests/test_tarefas.c src/tarefas.c src/portabilidade.c $(LDFLAGS) -o $@
test: $(TARGET) build/test_tarefas
	./build/test_tarefas
clean:
	rm -rf build $(TARGET)
