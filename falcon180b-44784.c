//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define PIXEL_SIZE 10
#define NUM_COLORS 8

// Define colors
#define BLACK 0
#define WHITE 1
#define RED 2
#define GREEN 3
#define BLUE 4
#define YELLOW 5
#define ORANGE 6
#define PURPLE 7

int main() {
    srand(time(0));
    int image[HEIGHT][WIDTH];

    // Initialize image with random colors
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = rand() % NUM_COLORS;
        }
    }

    // Print image
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            switch (image[i][j]) {
                case BLACK:
                    printf("\033[30m\033[40m");
                    break;
                case WHITE:
                    printf("\033[37m\033[40m");
                    break;
                case RED:
                    printf("\033[31m\033[40m");
                    break;
                case GREEN:
                    printf("\033[32m\033[40m");
                    break;
                case BLUE:
                    printf("\033[34m\033[40m");
                    break;
                case YELLOW:
                    printf("\033[33m\033[40m");
                    break;
                case ORANGE:
                    printf("\033[33m\033[40m");
                    break;
                case PURPLE:
                    printf("\033[35m\033[40m");
                    break;
            }
            printf("%c", 219 + (i * 3) + j);
        }
        printf("\033[0m\n");
    }

    return 0;
}