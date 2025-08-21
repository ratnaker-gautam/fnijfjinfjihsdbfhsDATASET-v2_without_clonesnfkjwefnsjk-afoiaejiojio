//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 50
#define MAX_ITERATIONS 1000

int fibonacci(int n) {
    if (n <= 1) {
        return n;
    }
    return fibonacci(n - 1) + fibonacci(n - 2);
}

void draw_fibonacci_spiral(int n) {
    int x = 0, y = 0;
    int dx = 1, dy = 1;
    int iterations = 0;

    while (iterations < MAX_ITERATIONS) {
        if (fibonacci(n) == 0) {
            x += dx;
            y += dy;
        } else if (fibonacci(n) == 1) {
            x += dx;
            y -= dy;
        } else {
            x -= dx;
            y -= dy;
        }

        if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
            break;
        }

        if (fibonacci(n) == 0) {
            printf(" ");
        } else {
            printf("#");
        }

        iterations++;
        n++;
    }
}

int main() {
    srand(time(NULL));
    int n = rand() % 100;

    printf("Fibonacci Spiral of %d iterations:\n", n);
    draw_fibonacci_spiral(n);

    return 0;
}