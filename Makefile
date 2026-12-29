all: xeza_linux

builds/.stamp:
	mkdir -p builds/
	touch $@

xeza_linux: builds/.stamp
	gcc -Wall -Wextra -O2 -DRELEASE -g main.c vendor/glad.c core/*.c core/util/*c tests/math_test.c -o builds/xeza -lglfw -lGL -lm

xeza_win: builds/.stamp
	x86_64-w64-mingw32-gcc -Wall -Wextra -O2 -DRELEASE -g main.c vendor/glad.c core/*.c core/util/*.c -Ivendor -Ivendor/glfw-win/include -Lvendor/glfw-win/lib-mingw-w64 -o builds/xeza.exe -lglfw3 -lopengl32 -lgdi32 -lm -static

test: builds/.stamp
	gcc -Wall -Wextra -g tests/math_test.c -o builds/math_test -lm

clean:
	rm -rf builds/
