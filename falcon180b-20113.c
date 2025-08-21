//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: brave
/* Brave Pixel Art Generator */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// Define pixel colors
#define BLACK 0
#define WHITE 1
#define RED 2
#define GREEN 3
#define BLUE 4
#define YELLOW 5
#define MAGENTA 6
#define CYAN 7

// Define pixel grid
int grid[HEIGHT][WIDTH];

// Function to initialize pixel grid with random colors
void init_grid() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 7;
        }
    }
}

// Function to print the pixel grid
void print_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            switch (grid[i][j]) {
                case BLACK:
                    printf("\x1b[30m  ");
                    break;
                case WHITE:
                    printf("\x1b[37m  ");
                    break;
                case RED:
                    printf("\x1b[31m  ");
                    break;
                case GREEN:
                    printf("\x1b[32m  ");
                    break;
                case BLUE:
                    printf("\x1b[34m  ");
                    break;
                case YELLOW:
                    printf("\x1b[33m  ");
                    break;
                case MAGENTA:
                    printf("\x1b[35m  ");
                    break;
                case CYAN:
                    printf("\x1b[36m  ");
                    break;
            }
        }
        printf("\n");
    }
}

// Function to generate random pixel art
void generate_art() {
    int x, y, color;
    for (int i = 0; i < 1000; i++) {
        x = rand() % WIDTH;
        y = rand() % HEIGHT;
        color = rand() % 7;
        grid[y][x] = color;
    }
}

// Main function
int main() {
    init_grid();
    print_grid();
    generate_art();
    print_grid();
    return 0;
}