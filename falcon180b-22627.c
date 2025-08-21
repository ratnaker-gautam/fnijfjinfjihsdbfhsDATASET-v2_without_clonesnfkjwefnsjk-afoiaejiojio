//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 1000
#define HEIGHT 1000
#define PIXEL_SIZE 1
#define PIXELS_PER_ROW WIDTH / PIXEL_SIZE
#define PIXELS_PER_COLUMN HEIGHT / PIXEL_SIZE
#define NUM_COLORS 16

// Color palette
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
#define LIGHT_RED 10
#define LIGHT_GREEN 11
#define LIGHT_BLUE 12
#define LIGHT_YELLOW 13
#define LIGHT_MAGENTA 14
#define LIGHT_CYAN 15

// Function to print a pixel
void print_pixel(int x, int y, int color) {
    printf("\033[48;2;%d;%d;%dm ", color, color, color);
}

// Function to generate a random color
int get_random_color() {
    return rand() % NUM_COLORS;
}

// Function to generate a random pixel art
void generate_pixel_art() {
    srand(time(NULL));

    for (int i = 0; i < PIXELS_PER_ROW; i++) {
        for (int j = 0; j < PIXELS_PER_COLUMN; j++) {
            int color = get_random_color();
            print_pixel(i, j, color);
        }
    }
}

int main() {
    generate_pixel_art();

    return 0;
}