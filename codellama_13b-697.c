//Code Llama-13B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: Sherlock Holmes
/*
 * Fibonacci Sequence Visualizer
 * A Sherlock Holmes-style program
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define NUM_ITERATIONS 100
#define WIDTH 80
#define HEIGHT 40

void draw_square(int x, int y, char color) {
    printf("\033[%d;%dH%c", y, x, color);
}

void draw_fibonacci(int n) {
    int x = 0, y = 0, x_inc = 1, y_inc = 1;
    char color = '*';

    for (int i = 0; i < NUM_ITERATIONS; i++) {
        draw_square(x, y, color);
        x += x_inc;
        y += y_inc;

        if (x == WIDTH || y == HEIGHT || x < 0 || y < 0) {
            x_inc *= -1;
            y_inc *= -1;
        }

        color = (color == '*') ? '.' : '*';
    }
}

int main() {
    srand(time(NULL));
    int n = 0;

    while (1) {
        draw_fibonacci(n);
        printf("\n\n");
        n++;
        sleep(1);
    }

    return 0;
}