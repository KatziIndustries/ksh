all:
	mkdir -p build
	gcc -Wall -Wextra -static src/*.c -o build/ksh

k:
	gcc -Wall -Wextra -ffreestanding -fno-builtin -fno-stack-protector -nostdinc -nostdlib -I../klibc/include -L../klibc -Wl,-rpath,'$ORIGIN/../../klibc' -Wl,-e,_start src/*.c ../klibc/ctl/start.S -lk -o build/ksh -g

clean:
	rm -fr build/
