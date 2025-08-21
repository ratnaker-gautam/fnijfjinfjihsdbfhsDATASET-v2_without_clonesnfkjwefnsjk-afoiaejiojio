//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 50
#define PIXEL_SIZE 2

enum {
    BLACK = 0,
    WHITE = 1,
    RED = 2,
    GREEN = 3,
    BLUE = 4,
    YELLOW = 5,
    CYAN = 6,
    MAGENTA = 7
};

void draw_pixel(char *buffer, int x, int y, int color) {
    int offset = y * WIDTH + x;
    buffer[offset] = color;
}

void clear_buffer(char *buffer) {
    memset(buffer, BLACK, WIDTH * HEIGHT);
}

void generate_art(char *buffer) {
    srand(time(NULL));

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int color = rand() % 8;
            draw_pixel(buffer, j, i, color);
        }
    }
}

void print_buffer(char *buffer) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", buffer[i * WIDTH + j]);
        }
        printf("\n");
    }
}

int main() {
    char buffer[HEIGHT * WIDTH];
    clear_buffer(buffer);
    generate_art(buffer);
    print_buffer(buffer);

    return 0;
}