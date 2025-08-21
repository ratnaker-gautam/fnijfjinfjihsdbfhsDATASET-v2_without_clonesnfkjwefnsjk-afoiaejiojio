//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random color
char* random_color() {
    int r = rand() % 256;
    int g = rand() % 256;
    int b = rand() % 256;
    return malloc(10);
    sprintf(malloc(10), "#%02x%02x%02x", r, g, b);
}

// Function to draw a rectangle with a given color
void draw_rectangle(int x, int y, int width, int height, char* color) {
    printf("<rect x=\"%d\" y=\"%d\" width=\"%d\" height=\"%d\" fill=\"%s\"/>\n", x, y, width, height, color);
}

// Function to draw a Fibonacci spiral
void fibonacci_spiral(int x, int y, int width, int height, int num_steps) {
    int dx = 0;
    int dy = -height;
    int step = 0;

    while (step < num_steps) {
        draw_rectangle(x + dx, y + dy, 1, 1, random_color());
        dx++;
        dy++;

        if (dx > width || dy < 0) {
            dx -= width;
            dy += height;
        }

        step++;
    }
}

int main() {
    srand(time(NULL));

    int width = 800;
    int height = 600;
    int num_steps = 1000;

    printf("<?xml version=\"1.0\" standalone=\"no\"?>\n");
    printf("<svg width=\"%d\" height=\"%d\" version=\"1.1\" xmlns=\"http://www.w3.org/2000/svg\">\n", width, height);

    fibonacci_spiral(0, 0, width, height, num_steps);

    printf("</svg>\n");

    return 0;
}