CC = gcc
ASM = nasm

CFLAGS = -m32 -std=c99 -Wall -Wextra -O2
ASFLAGS = -f elf32
LDFLAGS = -m32 -no-pie

.PHONY: all, clean, test

all: integral

# Компиляция C-файлов
integral.o: integral.c
	$(CC) $(CFLAGS) -c -o $@ $<

integral_main.o: integral_main.c
	$(CC) $(CFLAGS) -c -o $@ $<

tests.o: tests.c
	$(CC) $(CFLAGS) -c -o $@ $<

# Компиляция NASM-файла
functions.o: functions.asm
	$(ASM) $(ASFLAGS) -o $@ $<

# Линковка основной программы
integral: integral_main.o integral.o functions.o
	$(CC) $(LDFLAGS) -o $@ $^

# Цель для запуска тестов
test: tests.o integral.o functions.o
	$(CC) $(LDFLAGS) -o test tests.o integral.o functions.o -lm
	./test

# Очистка
clean:
	rm -f *.o integral test
