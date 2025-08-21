//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 100
#define HEIGHT 100

// Define the color palette
#define BLACK 0
#define WHITE 1
#define RED 2
#define GREEN 3
#define BLUE 4

// Define the pixel structure
typedef struct {
    int x;
    int y;
    int color;
} Pixel;

// Function to generate a random color from the palette
int random_color() {
    return rand() % 5;
}

// Function to generate a random pixel
Pixel random_pixel() {
    Pixel p;
    p.x = rand() % WIDTH;
    p.y = rand() % HEIGHT;
    p.color = random_color();
    return p;
}

// Function to print the pixel art
void print_pixels(Pixel pixels[], int count) {
    for (int i = 0; i < count; i++) {
        printf("%d,%d,%d\n", pixels[i].x, pixels[i].y, pixels[i].color);
    }
}

// Function to generate the pixel art
void generate_art(Pixel pixels[], int count) {
    // Initialize the pixels to black
    for (int i = 0; i < count; i++) {
        pixels[i].color = BLACK;
    }

    // Generate some random pixels
    srand(time(NULL));
    for (int i = 0; i < WIDTH * HEIGHT / 10; i++) {
        Pixel p = random_pixel();
        pixels[p.y * WIDTH + p.x] = p;
    }
}

int main() {
    // Allocate memory for the pixel art
    Pixel pixels[WIDTH * HEIGHT];

    // Generate the pixel art
    generate_art(pixels, WIDTH * HEIGHT);

    // Print the pixel art
    print_pixels(pixels, WIDTH * HEIGHT);

    return 0;
}