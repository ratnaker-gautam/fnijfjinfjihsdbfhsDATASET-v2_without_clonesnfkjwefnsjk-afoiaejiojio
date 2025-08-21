//MISTRAL-7B DATASET v1.0 Category: Pixel Art Generator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 8
#define HEIGHT 8
#define BLOCK_SIZE 3

typedef struct {
    unsigned char r, g, b;
} pixel;

void init_heart(pixel heart[WIDTH][HEIGHT]) {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if ((i < 2 || i > HEIGHT - 2) || (j < 2 || j > WIDTH - 2)) {
                heart[j][i] = (pixel) { 0, 0, 0 };
            } else if ((i == 1 && j == 3) || (i == 1 && j == 4) ||
                       (i == 5 && j == 3) || (i == 5 && j == 4)) {
                heart[j][i] = (pixel) { 255, 0, 0 }; // Red
            } else if ((i == 1 && j == 5) || (i == 1 && j == 6) ||
                       (i == 5 && j == 5) || (i == 5 && j == 6)) {
                heart[j][i] = (pixel) { 0, 0, 255 }; // Blue
            } else {
                heart[j][i] = (pixel) { 255, 255, 255 }; // White
            }
        }
    }
}

void print_pixel_art(pixel art[WIDTH][HEIGHT]) {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%s%d%s",
                i == 0 ? "\033[1;31m[" : "",
                art[j][i].b > 128 ? 'B' : art[j][i].r > 128 ? 'R' : '.',
                i == HEIGHT - 1 ? "\033[0m]" : "");
        }
        printf("\n");
    }
}

int main() {
    pixel heart[WIDTH][HEIGHT];

    puts("Romeo and Juliet Pixel Art Generator\n");
    init_heart(heart);
    print_pixel_art(heart);

    return 0;
}