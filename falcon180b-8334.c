//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 50
#define PIXEL_SIZE 2

// Define colors
#define BLACK 0
#define WHITE 1
#define RED 2
#define GREEN 3
#define BLUE 4
#define YELLOW 5
#define MAGENTA 6
#define CYAN 7
#define ORANGE 8
#define BROWN 9
#define LIGHT_GRAY 10
#define DARK_GRAY 11
#define LIGHT_BLUE 12
#define LIGHT_GREEN 13
#define LIGHT_RED 14
#define LIGHT_MAGENTA 15
#define LIGHT_YELLOW 16
#define LIGHT_CYAN 17

// Define pixel array
int pixel_array[HEIGHT][WIDTH];

// Function to initialize pixel array with random colors
void init_pixel_array() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            pixel_array[i][j] = rand() % 17; // 17 colors including BLACK
        }
    }
}

// Function to draw a pixel
void draw_pixel(int x, int y, int color) {
    printf("\033[38;5;%dm ", color);
}

// Function to draw the pixel art
void draw_pixel_art() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            draw_pixel(j * PIXEL_SIZE, i * PIXEL_SIZE, pixel_array[i][j]);
        }
    }
}

// Main function
int main() {
    init_pixel_array();
    draw_pixel_art();
    return 0;
}