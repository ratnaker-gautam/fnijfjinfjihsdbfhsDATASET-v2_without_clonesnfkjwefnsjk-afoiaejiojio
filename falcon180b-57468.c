//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define PIXEL_SIZE 3
#define NUM_COLORS 9

enum {
    BLACK = 0,
    WHITE = 1,
    RED = 2,
    GREEN = 3,
    BLUE = 4,
    YELLOW = 5,
    CYAN = 6,
    MAGENTA = 7,
    ORANGE = 8
};

void init_pixels(int pixels[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            pixels[i][j] = BLACK;
        }
    }
}

void print_pixels(int pixels[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", pixels[i][j]? "#" : " ");
        }
        printf("\n");
    }
}

void generate_art(int pixels[HEIGHT][WIDTH]) {
    srand(time(NULL));

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int color = rand() % NUM_COLORS;

            switch (color) {
                case BLACK:
                    pixels[i][j] = BLACK;
                    break;
                case WHITE:
                    pixels[i][j] = WHITE;
                    break;
                case RED:
                    pixels[i][j] = RED;
                    break;
                case GREEN:
                    pixels[i][j] = GREEN;
                    break;
                case BLUE:
                    pixels[i][j] = BLUE;
                    break;
                case YELLOW:
                    pixels[i][j] = YELLOW;
                    break;
                case CYAN:
                    pixels[i][j] = CYAN;
                    break;
                case MAGENTA:
                    pixels[i][j] = MAGENTA;
                    break;
                case ORANGE:
                    pixels[i][j] = ORANGE;
                    break;
            }
        }
    }
}

int main() {
    int pixels[HEIGHT][WIDTH];

    init_pixels(pixels);
    generate_art(pixels);
    print_pixels(pixels);

    return 0;
}