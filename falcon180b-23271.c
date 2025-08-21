//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600

// Define colors
#define BLACK 0
#define WHITE 1
#define RED 2
#define GREEN 3
#define BLUE 4
#define YELLOW 5
#define CYAN 6
#define MAGENTA 7

// Define struct for a pixel
typedef struct {
    int x;
    int y;
    int color;
} Pixel;

// Generate a random color
int random_color() {
    return rand() % 8;
}

// Generate a random pixel
Pixel random_pixel() {
    Pixel p;
    p.x = rand() % WIDTH;
    p.y = rand() % HEIGHT;
    p.color = random_color();
    return p;
}

// Print a pixel
void print_pixel(Pixel p) {
    printf("(%d, %d, %d)\n", p.x, p.y, p.color);
}

// Generate random pixels and print them
void generate_pixels(int num_pixels) {
    srand(time(NULL));
    for (int i = 0; i < num_pixels; i++) {
        Pixel p = random_pixel();
        print_pixel(p);
    }
}

int main() {
    generate_pixels(100);
    return 0;
}