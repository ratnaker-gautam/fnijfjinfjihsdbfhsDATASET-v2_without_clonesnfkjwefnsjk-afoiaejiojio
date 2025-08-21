//Falcon-180B DATASET v1.0 Category: Image to ASCII art converter ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 100
#define HEIGHT 100

enum Pixel {
    BLACK = 0,
    WHITE = 1,
    GRAY = 2
};

typedef struct {
    int x;
    int y;
    enum Pixel color;
} Pixel;

Pixel image[HEIGHT][WIDTH];

void init_image() {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            image[i][j].color = BLACK;
        }
    }
}

void set_pixel(int x, int y, enum Pixel color) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        image[y][x].color = color;
    }
}

void print_ascii_art() {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            switch (image[i][j].color) {
                case BLACK:
                    printf(" ");
                    break;
                case WHITE:
                    printf("#");
                    break;
                case GRAY:
                    printf(".");
                    break;
            }
        }
        printf("\n");
    }
}

int main() {
    init_image();

    set_pixel(0, 0, WHITE);
    set_pixel(0, 1, WHITE);
    set_pixel(1, 0, WHITE);
    set_pixel(1, 1, WHITE);

    set_pixel(50, 0, BLACK);
    set_pixel(50, 1, BLACK);
    set_pixel(51, 0, BLACK);
    set_pixel(51, 1, BLACK);

    set_pixel(75, 25, WHITE);
    set_pixel(76, 25, WHITE);
    set_pixel(77, 25, WHITE);

    print_ascii_art();

    return 0;
}