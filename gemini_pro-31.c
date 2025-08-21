//GEMINI-pro DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_ITERATIONS 1000

typedef struct {
    int x;
    int y;
} point;

point fibonacci(int n) {
    if (n == 0) {
        return (point) {0, 0};
    } else if (n == 1) {
        return (point) {1, 0};
    } else {
        point p1 = fibonacci(n - 1);
        point p2 = fibonacci(n - 2);
        return (point) {p1.x + p2.x, p1.y + p2.y};
    }
}

void draw_fibonacci(int n) {
    int i, j;
    char grid[HEIGHT][WIDTH];

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            grid[i][j] = ' ';
        }
    }

    point p = fibonacci(n);
    grid[p.y][p.x] = '*';

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int i;

    for (i = 0; i < MAX_ITERATIONS; i++) {
        draw_fibonacci(i);
        printf("\n");
    }

    return 0;
}