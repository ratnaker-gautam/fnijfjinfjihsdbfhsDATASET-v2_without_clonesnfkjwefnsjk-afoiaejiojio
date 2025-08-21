//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_DEPTH 10

// Define the color palette
#define BLACK 0x000000
#define WHITE 0xFFFFFF
#define RED 0xFF0000
#define GREEN 0x00FF00
#define BLUE 0x0000FF
#define YELLOW 0xFFFF00
#define CYAN 0x00FFFF
#define MAGENTA 0xFF00FF
#define ORANGE 0xFFA500

// Function to generate a random color
int random_color() {
    int r = rand() % 256;
    int g = rand() % 256;
    int b = rand() % 256;
    return (r << 16) | (g << 8) | b;
}

// Function to draw a pixel
void draw_pixel(int x, int y, int color) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        int index = (y * WIDTH + x) * 3;
        unsigned char *pixel = (unsigned char *)malloc(3 * sizeof(unsigned char));
        pixel[0] = (color >> 16) & 0xFF;
        pixel[1] = (color >> 8) & 0xFF;
        pixel[2] = color & 0xFF;
        fwrite(pixel, 1, 3, stdout);
    }
}

// Recursive function to generate a fractal tree
void fractal_tree(int x, int y, int depth, int angle, int branch_length) {
    if (depth == 0) {
        draw_pixel(x, y, random_color());
        return;
    }

    int new_x = x + cos(angle) * branch_length;
    int new_y = y + sin(angle) * branch_length;

    fractal_tree(new_x, new_y, depth - 1, angle + M_PI / 6, branch_length * 0.8);
    fractal_tree(new_x, new_y, depth - 1, angle - M_PI / 6, branch_length * 0.8);
}

// Main function to generate the pixel art
int main() {
    srand(time(NULL));

    printf("P6\n%d %d\n255\n", WIDTH, HEIGHT);

    fractal_tree(WIDTH / 2, HEIGHT - 50, MAX_DEPTH, -M_PI / 2, 100);

    return 0;
}