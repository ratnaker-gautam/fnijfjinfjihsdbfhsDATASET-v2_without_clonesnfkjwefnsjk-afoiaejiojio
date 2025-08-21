//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define COLOR_RED 0xff0000
#define COLOR_GREEN 0x00ff00
#define COLOR_BLUE 0x0000ff

typedef struct {
    int x, y;
} Point;

void draw_pixel(int x, int y, int color) {
    printf("%c%c%c", (color >> 16) & 0xff, (color >> 8) & 0xff, color & 0xff);
}

void draw_line(int x1, int y1, int x2, int y2, int color) {
    int dx = x2 - x1;
    int dy = y2 - y1;
    int steps = abs(dx);
    int error = dx / 2;
    int y = y1;
    while (steps > 0) {
        draw_pixel(x1, y, color);
        if (error > -dx) {
            x1 += 1;
            error -= dy;
        } else {
            error += dy;
        }
        y += 1;
        steps--;
    }
}

void fractal(int x1, int y1, int x2, int y2, int iterations) {
    int dx = x2 - x1;
    int dy = y2 - y1;
    int x = x1;
    int y = y1;
    int count = 0;

    while (count < iterations) {
        if (dx == 0 && dy == 0) {
            draw_pixel(x, y, COLOR_RED);
            break;
        }
        int new_x = x + (dx / 2);
        int new_y = y + (dy / 2);
        int new_dx = abs(dx / 2);
        int new_dy = abs(dy / 2);
        if (new_dx == 0) {
            new_dx = new_dy;
        }
        if (new_dy == 0) {
            new_dy = new_dx;
        }
        int new_count = count + 1;
        fractal(x, y, new_x, new_y, new_count);
        x = new_x;
        y = new_y;
        dx = new_dx;
        dy = new_dy;
        count++;
    }
}

int main() {
    int x1 = -WIDTH / 2 - 10;
    int y1 = -HEIGHT / 2 - 10;
    int x2 = WIDTH / 2 + 10;
    int y2 = HEIGHT / 2 + 10;
    fractal(x1, y1, x2, y2, MAX_ITERATIONS);
    return 0;
}