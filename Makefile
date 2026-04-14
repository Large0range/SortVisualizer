
main: main.c
	gcc -o main main.c sorting.c stack.c -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

raw: sorting.c sorting.h raw.c
	gcc -o raw raw.c sorting.c stack.c -lm `sdl2-config --cflags --libs` -fsanitize=address
