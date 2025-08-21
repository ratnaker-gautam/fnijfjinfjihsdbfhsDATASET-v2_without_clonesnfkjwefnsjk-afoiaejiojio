//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define BLACK 0
#define WHITE 1
#define RANDOM_SEED 42

void init_screen(char screen[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            screen[y][x] = BLACK;
        }
    }
}

void draw_pixel(char screen[HEIGHT][WIDTH], int x, int y, int color) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        screen[y][x] = color;
    }
}

void generate_random_art(char screen[HEIGHT][WIDTH]) {
    srand(RANDOM_SEED);
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int color = rand() % 2;
            draw_pixel(screen, x, y, color);
        }
    }
}

void print_screen(char screen[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (screen[y][x] == BLACK) {
                printf("  ");
            } else {
                printf("██");
            }
        }
        printf("\n");
    }
}

int main() {
    char screen[HEIGHT][WIDTH];
    init_screen(screen);
    generate_random_art(screen);
    print_screen(screen);
    return 0;
}