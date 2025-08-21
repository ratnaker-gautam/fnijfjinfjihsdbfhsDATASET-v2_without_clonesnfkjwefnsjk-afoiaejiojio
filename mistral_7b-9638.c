//MISTRAL-7B DATASET v1.0 Category: Geometric algorithms ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct { double x, y; } point_t;

point_t midpoint(point_t p1, point_t p2) {
    point_t mid;
    mid.x = (p1.x + p2.x) / 2;
    mid.y = (p1.y + p2.y) / 2;
    return mid;
}

void draw_line(point_t p1, point_t p2, int size) {
    int x0, y0, x1, y1;
    double dx, dy, steps;

    x0 = round(p1.x);
    y0 = round(p1.y);
    x1 = round(p2.x);
    y1 = round(p2.y);

    dx = fabs(x1 - x0);
    dy = fabs(y1 - y0);

    if (dx > dy) {
        steps = dx;
    } else {
        steps = dy;
    }

    putpixel(x0, y0, size);

    if (x0 < x1) {
        for (int i = 0; i <= steps; i++) {
            x0 += 1;
            y0 += (y1 - y0) / (x1 - x0);
            putpixel(round(x0), round(y0), size);
        }
    } else {
        for (int i = 0; i <= steps; i++) {
            y0 += 1;
            x0 -= (x0 - x1) / (y1 - y0);
            putpixel(round(x0), round(y0), size);
        }
    }
}

void putpixel(int x, int y, int size) {
    // your putpixel implementation here
}

int main() {
    point_t p1 = { 1.5, 2.3 };
    point_t p2 = { 4.7, 5.9 };
    point_t mid = midpoint(p1, p2);

    printf("Midpoint: (%f, %f)\n", mid.x, mid.y);

    int w = 500, h = 500;
    point_t screen[w * h];

    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            screen[y * w + x].x = x;
            screen[y * w + x].y = y;
        }
    }

    draw_line(p1, p2, 10);

    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            if (screen[y * w + x].x == round(p1.x) && screen[y * w + x].y == round(p1.y)) {
                putpixel(x, y, 255);
            }
            if (screen[y * w + x].x == round(p2.x) && screen[y * w + x].y == round(p2.y)) {
                putpixel(x, y, 0);
            }
        }
    }

    return 0;
}