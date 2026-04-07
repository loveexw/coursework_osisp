all:
	gcc -c main.c
	gcc -c sysinfo.c
	gcc -c ui.c
	gcc -c config.c
	nasm -f elf64 asmfunc.asm
	gcc *.o -lncurses -o monitor

clean:
	rm -f *.o monitor
