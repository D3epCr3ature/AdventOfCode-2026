
.PHONY: run clean

all: main.elf

main.elf: main.c
	gcc -Wall -o $@ $<

run: main.elf
	./$<

clean:
	rm -rf *.elf
