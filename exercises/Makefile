CFLAGS = -Wall -Wextra -g -O0

all: run

builds/.stamp:
	mkdir -p builds/
	touch $@

run: builds/.stamp
	gcc $(CFLAGS) main.c -o builds/copies
	./builds/copies

asan: builds/.stamp
	gcc $(CFLAGS) -fsanitize=address main.c -o builds/copies_asan
	# setarch -R turns off address randomization: GCC 12's sanitizer hangs without it on newer WSL kernels
	ASAN_OPTIONS=detect_stack_use_after_return=1 setarch $$(uname -m) -R ./builds/copies_asan

clean:
	rm -rf builds/
