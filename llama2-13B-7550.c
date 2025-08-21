//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define PI 3.14159

// Define a struct for a color
struct color {
    int r;
    int g;
    int b;
};

// Define a function to generate a color
struct color gen_color() {
    int r = rand() % 255;
    int g = rand() % 255;
    int b = rand() % 255;
    return (struct color) {r, g, b};
}

// Define a function to draw a line
void draw_line(int x1, int y1, int x2, int y2, struct color color) {
    int dx = x2 - x1;
    int dy = y2 - y1;
    int dot = dx * dx + dy * dy;
    int distance = sqrt(dot);
    int step = distance / 10;
    for (int i = 0; i < distance; i += step) {
        printf("%.2f ", (double)i / distance * 10);
        putchar(color.r * (i % step) / step + '0');
        putchar(color.g * (i % step) / step + '0');
        putchar(color.b * (i % step) / step + '0');
        putchar(' ');
    }
}

// Define a function to draw a circle
void draw_circle(int x, int y, int radius, struct color color) {
    int dx = 0;
    int dy = 0;
    int dot = dx * dx + dy * dy;
    int distance = sqrt(dot);
    int step = distance / 10;
    for (int i = 0; i < distance; i += step) {
        printf("%.2f ", (double)i / distance * 10);
        putchar(color.r * (i % step) / step + '0');
        putchar(color.g * (i % step) / step + '0');
        putchar(color.b * (i % step) / step + '0');
        putchar(' ');
    }
}

// Define a function to draw a rectangle
void draw_rectangle(int x, int y, int width, int height, struct color color) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            printf("%.2f ", (double)j / width * 10);
            putchar(color.r * (j % width) / width + '0');
            putchar(color.g * (j % width) / width + '0');
            putchar(color.b * (j % width) / width + '0');
            putchar(' ');
        }
        putchar('\n');
    }
}

int main() {
    // Generate a random color
    struct color color = gen_color();

    // Draw a line from (0, 0) to (100, 100)
    draw_line(0, 0, 100, 100, color);

    // Draw a circle at (50, 50) with a radius of 25
    draw_circle(50, 50, 25, color);

    // Draw a rectangle at (0, 0) with a width of 100 and a height of 50
    draw_rectangle(0, 0, 100, 50, color);

    return 0;
}