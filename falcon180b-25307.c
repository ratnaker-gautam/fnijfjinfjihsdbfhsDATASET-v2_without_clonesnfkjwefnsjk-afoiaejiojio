//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <stdbool.h>

#define MAX_TERMS 100000

typedef struct {
    int x;
    int y;
} Point;

void draw_point(int x, int y) {
    printf("*");
}

void draw_line(int x1, int y1, int x2, int y2) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = x1 < x2? 1 : -1;
    int sy = y1 < y2? 1 : -1;
    int err = dx - dy;

    while (true) {
        draw_point(x1, y1);
        if (x1 == x2 && y1 == y2) {
            break;
        }
        int e2 = err;
        if (e2 > -dx) {
            err -= dy;
            x1 += sx;
        }
        if (e2 < dy) {
            err += dx;
            y1 += sy;
        }
    }
}

void draw_fibonacci(int x1, int y1, int x2, int y2, int n) {
    Point p1 = { x1, y1 };
    Point p2 = { x2, y2 };
    int dx = p2.x - p1.x;
    int dy = p2.y - p1.y;
    int nx = dx / n;
    int ny = dy / n;

    for (int i = 0; i < n; i++) {
        Point p = { p1.x + i * nx, p1.y + i * ny };
        draw_point(p.x, p.y);
    }
}

int main() {
    srand(time(0));
    int n = rand() % MAX_TERMS + 1;
    printf("Fibonacci sequence of length %d:\n", n);

    int a = 0;
    int b = 1;
    int c = 0;
    int d = 1;

    for (int i = 0; i < n; i++) {
        int x1 = i * 20;
        int y1 = 0;
        int x2 = x1 + 10;
        int y2 = (int) (log((double) b) / log(2.0)) * 10;
        draw_fibonacci(x1, y1, x2, y2, n);

        int temp = a;
        a = b;
        b += c;
        c = temp;
        temp = d;
        d += c;
        c = temp;
    }

    return 0;
}