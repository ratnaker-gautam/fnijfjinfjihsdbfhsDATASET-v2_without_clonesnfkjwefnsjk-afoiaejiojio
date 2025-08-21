//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_COLOR 255

// Function to generate random color
int random_color() {
    return rand() % MAX_COLOR;
}

// Function to draw a pixel
void draw_pixel(int x, int y, int color) {
    printf("%d ", color);
}

// Function to generate fractal pattern
void generate_fractal(int x1, int y1, int x2, int y2, int depth) {
    int dx = x2 - x1;
    int dy = y2 - y1;
    int err = 0;
    int s = rand() % 8; // Random step size

    for (int i = 0; i < depth; i++) {
        draw_pixel(x1, y1, random_color());
        int e2 = err;
        if (e2 > -dx) {
            err -= dy;
            x1 += s;
        }
        if (e2 < dy) {
            err += dx;
            y1 += s;
        }
    }
}

int main() {
    srand(time(NULL));

    printf("P6\n%d %d\n%d\n", WIDTH, HEIGHT, MAX_COLOR);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int color = random_color();
            printf("%d ", color);
        }
    }

    return 0;
}