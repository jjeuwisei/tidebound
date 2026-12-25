clang -std=c11 -g -O0 -Wall -Wextra \
main.c -o main $(pkg-config --cflags --libs sdl2 SDL2_image) -lGL -lm && ./main
