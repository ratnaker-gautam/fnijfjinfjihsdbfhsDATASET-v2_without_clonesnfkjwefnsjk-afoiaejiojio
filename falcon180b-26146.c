//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_COLORS 256

// Define the color palette
int colors[MAX_COLORS];

// Initialize the color palette
void init_colors() {
    int i;
    for (i = 0; i < MAX_COLORS; i++) {
        colors[i] = rand() % 256;
    }
}

// Draw a pixel
void draw_pixel(int x, int y, int color) {
    int index = (y * WIDTH) + x;
    printf("\033[38;2;%d;%d;%dm ", color, color, color);
}

// Clear the screen
void clear_screen() {
    printf("\033[H\033[2J");
}

// Generate a new shape
void generate_shape() {
    int x1 = rand() % WIDTH;
    int y1 = rand() % HEIGHT;
    int x2 = rand() % WIDTH;
    int y2 = rand() % HEIGHT;
    int color = rand() % MAX_COLORS;
    int dx = x2 - x1;
    int dy = y2 - y1;
    int steps = 0;
    int err = dx - dy;

    while (steps < 100) {
        draw_pixel(x1, y1, colors[color]);
        if (2 * err >= -dy) {
            y1 += 1;
            err += 2 * dy - 2 * dx;
        } else {
            x1 += 1;
            err += 2 * dx - 2 * dy;
        }
        steps++;
    }
}

// Main function
int main() {
    srand(time(NULL));
    init_colors();
    clear_screen();

    while (1) {
        generate_shape();
        usleep(100000); // Sleep for 100ms
    }

    return 0;
}