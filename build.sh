clang -std=c11 -g -O0 -Wall -Wextra -APPLE=1 $(pkg-config --cflags --libs sdl2) -framework OpenGL main.c -o main && ./main
