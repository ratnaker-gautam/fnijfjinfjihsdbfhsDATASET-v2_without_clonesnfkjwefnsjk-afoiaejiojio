//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 50
#define BLACK 0
#define WHITE 1
#define RED 2
#define GREEN 3
#define BLUE 4
#define YELLOW 5
#define MAGENTA 6
#define CYAN 7

void generateRandomPixel(int *pixel) {
    *pixel = rand() % 8;
}

void printPixel(int pixel) {
    if (pixel == BLACK) {
        printf("  ");
    } else if (pixel == WHITE) {
        printf("██");
    } else if (pixel == RED) {
        printf("██");
    } else if (pixel == GREEN) {
        printf("██");
    } else if (pixel == BLUE) {
        printf("██");
    } else if (pixel == YELLOW) {
        printf("██");
    } else if (pixel == MAGENTA) {
        printf("██");
    } else if (pixel == CYAN) {
        printf("██");
    }
}

int main() {
    srand(time(NULL));
    int pixels[WIDTH][HEIGHT];
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            generateRandomPixel(&pixels[i][j]);
        }
    }
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printPixel(pixels[i][j]);
        }
        printf("\n");
    }
    return 0;
}