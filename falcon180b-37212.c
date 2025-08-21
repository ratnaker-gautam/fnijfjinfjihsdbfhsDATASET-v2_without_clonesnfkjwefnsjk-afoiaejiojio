//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// Define the colors for the pixels
#define BLACK 0
#define WHITE 1
#define RED 2
#define GREEN 3
#define BLUE 4

// Function to generate a random color
int random_color() {
    int color;
    color = rand() % 5;
    return color;
}

// Function to generate a random pixel
int random_pixel() {
    int x, y;
    x = rand() % WIDTH;
    y = rand() % HEIGHT;
    return y * WIDTH + x;
}

// Function to draw a pixel with the given color
void draw_pixel(int pixel, int color) {
    printf("\033[48;5;%dm\033[38;5;%dm ", color, color);
}

// Function to clear the screen
void clear_screen() {
    printf("\033[H\033[2J");
}

// Function to generate a random art pattern
void generate_art() {
    int i, j, pixel, color;
    srand(time(NULL));
    clear_screen();
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            pixel = random_pixel();
            color = random_color();
            draw_pixel(pixel, color);
        }
    }
}

// Main function to run the program
int main() {
    generate_art();
    return 0;
}