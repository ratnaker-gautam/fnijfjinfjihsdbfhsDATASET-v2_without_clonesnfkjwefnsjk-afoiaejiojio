//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_COLOR 255

// Struct to hold pixel data
typedef struct {
    int x;
    int y;
    int r;
    int g;
    int b;
} Pixel;

// Function to generate a random color
void random_color(int* r, int* g, int* b) {
    *r = rand() % MAX_COLOR;
    *g = rand() % MAX_COLOR;
    *b = rand() % MAX_COLOR;
}

// Function to draw a pixel
void draw_pixel(Pixel* pixel) {
    int x = pixel->x;
    int y = pixel->y;
    int r = pixel->r;
    int g = pixel->g;
    int b = pixel->b;

    printf("%d,%d:%d,%d,%d\n", x, y, r, g, b);
}

// Function to generate a random pixel
void random_pixel(Pixel* pixel) {
    pixel->x = rand() % WIDTH;
    pixel->y = rand() % HEIGHT;
    random_color(&pixel->r, &pixel->g, &pixel->b);
}

// Function to generate a random art piece
void generate_art(Pixel* pixels, int num_pixels) {
    srand(time(NULL));

    for (int i = 0; i < num_pixels; i++) {
        random_pixel(&pixels[i]);
    }
}

int main() {
    Pixel pixels[10000];
    int num_pixels = 10000;

    generate_art(pixels, num_pixels);

    return 0;
}