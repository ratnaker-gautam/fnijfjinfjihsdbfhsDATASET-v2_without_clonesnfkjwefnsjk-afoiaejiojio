//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define BRANCH_ANGLE 25

typedef struct {
    int x, y;
} point_t;

void draw_line(point_t p1, point_t p2, int color) {
    int x1 = p1.x, y1 = p1.y;
    int x2 = p2.x, y2 = p2.y;
    int dx = abs(x2 - x1), sx = x1 < x2? 1 : -1;
    int dy = abs(y2 - y1), sy = y1 < y2? 1 : -1;
    int err = dx + dy, e2 = 0;
    while (1) {
        draw_pixel(x1, y1, color);
        if (x1 == x2 && y1 == y2) break;
        e2 = err;
        if (e2 <= dy) { err += dy; x1 += sx; }
        if (e2 > dx || (e2 == dx && sx == 1)) { err += dx; y1 += sy; }
    }
}

void draw_pixel(int x, int y, int color) {
    printf("%c%c%c", 0x1b, '[', (y * 6 + x) % 256);
    printf("%c", color);
    printf("%c", 0x1b, '[', 0);
}

int iterate(point_t p, int iterations, int color) {
    if (iterations == 0) {
        draw_pixel(p.x, p.y, color);
        return 1;
    }
    point_t v = { p.x + (p.y - HEIGHT / 2) * tan(3.14159265358979323846 / 180.0 * BRANCH_ANGLE), p.y };
    return iterate(v, iterations - 1, color) && iterate(p, iterations - 1, color);
}

int main() {
    srand(time(NULL));
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int color = rand() % 7 + 30;
            point_t p = { x, y };
            iterate(p, MAX_ITERATIONS, color);
        }
    }
    return 0;
}