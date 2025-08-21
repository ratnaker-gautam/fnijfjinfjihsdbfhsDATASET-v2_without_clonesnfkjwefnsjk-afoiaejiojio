//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define PIXEL_SIZE 2
#define NUM_COLORS 7

enum color {
    BLACK,
    WHITE,
    RED,
    GREEN,
    BLUE,
    YELLOW,
    PINK
};

void draw_pixel(int x, int y, enum color color) {
    printf("\x1b[38;5;%dm ", color);
}

void clear_screen() {
    printf("\x1b[2J");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            draw_pixel(j, i, BLACK);
        }
    }
}

void generate_art() {
    srand(time(NULL));

    int bg_color = rand() % NUM_COLORS;
    clear_screen();

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            enum color color = (i + j) % NUM_COLORS;
            draw_pixel(j, i, color);
        }
    }

    printf("\x1b[0m");
}

int main() {
    generate_art();

    return 0;
}