//MISTRAL-7B DATASET v1.0 Category: Geometric algorithms ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_DEPTH 10
#define LEFT 0
#define RIGHT 1

typedef struct {
    int x, y;
} point;

void midpoint(point start, point end, int depth) {
    double dx = end.x - start.x, dy = end.y - start.y;
    double x1, y1, x2, y2, x3, y3, x4, y4;

    if (depth > MAX_DEPTH)
        return;

    x1 = start.x + (dx * 0.33333);
    y1 = start.y + (dy * 0.33333);
    x2 = end.x - (dx * 0.33333);
    y2 = end.y - (dy * 0.33333);

    midpoint((point){x1, y1}, (point){x2, y2}, depth + 1);

    x3 = start.x + (dx * 0.66667);
    y3 = start.y + (dy * 0.66667);
    midpoint((point){x3, y3}, end, depth + 1);

    x4 = end.x - (dx * 0.66667);
    y4 = end.y - (dy * 0.66667);
    midpoint((point){x4, y4}, (point){x3, y3}, depth + 1);
}

int main() {
    point start = {WIDTH / 2, HEIGHT};
    point end = {WIDTH / 2, 0};

    midpoint(start, end, 0);

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            point p = {i, j};
            if (p.x > start.x && p.x < end.x && p.y > start.y && p.y < end.y)
                putchar('*');
            else
                putchar(' ');
        }
        putchar('\n');
    }

    return 0;
}