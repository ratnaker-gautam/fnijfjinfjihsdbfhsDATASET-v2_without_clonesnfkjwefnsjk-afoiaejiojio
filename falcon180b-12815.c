//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100
#define COLORS 16

// Define colors
#define BLACK 0
#define WHITE 1
#define RED 2
#define GREEN 3
#define BLUE 4
#define YELLOW 5
#define MAGENTA 6
#define CYAN 7
#define GRAY 8
#define DARK_GRAY 9
#define LIGHT_RED 10
#define LIGHT_GREEN 11
#define LIGHT_BLUE 12
#define LIGHT_YELLOW 13
#define LIGHT_MAGENTA 14
#define LIGHT_CYAN 15

int main() {
    srand(time(NULL));
    int pixels[WIDTH][HEIGHT];

    for(int i = 0; i < WIDTH; i++) {
        for(int j = 0; j < HEIGHT; j++) {
            pixels[i][j] = rand() % COLORS;
        }
    }

    for(int i = 0; i < WIDTH; i++) {
        for(int j = 0; j < HEIGHT; j++) {
            if(pixels[i][j] == BLACK) {
                printf("\x1b[30m\x1b[40m");
            } else if(pixels[i][j] == WHITE) {
                printf("\x1b[37m\x1b[40m");
            } else if(pixels[i][j] == RED) {
                printf("\x1b[31m\x1b[40m");
            } else if(pixels[i][j] == GREEN) {
                printf("\x1b[32m\x1b[40m");
            } else if(pixels[i][j] == BLUE) {
                printf("\x1b[34m\x1b[40m");
            } else if(pixels[i][j] == YELLOW) {
                printf("\x1b[33m\x1b[40m");
            } else if(pixels[i][j] == MAGENTA) {
                printf("\x1b[35m\x1b[40m");
            } else if(pixels[i][j] == CYAN) {
                printf("\x1b[36m\x1b[40m");
            } else if(pixels[i][j] == GRAY) {
                printf("\x1b[30m\x1b[40m");
            } else if(pixels[i][j] == DARK_GRAY) {
                printf("\x1b[30m\x1b[40m");
            } else if(pixels[i][j] == LIGHT_RED) {
                printf("\x1b[31m\x1b[40m");
            } else if(pixels[i][j] == LIGHT_GREEN) {
                printf("\x1b[32m\x1b[40m");
            } else if(pixels[i][j] == LIGHT_BLUE) {
                printf("\x1b[34m\x1b[40m");
            } else if(pixels[i][j] == LIGHT_YELLOW) {
                printf("\x1b[33m\x1b[40m");
            } else if(pixels[i][j] == LIGHT_MAGENTA) {
                printf("\x1b[35m\x1b[40m");
            } else if(pixels[i][j] == LIGHT_CYAN) {
                printf("\x1b[36m\x1b[40m");
            }
        }
    }

    return 0;
}