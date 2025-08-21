//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: rigorous
#include<stdio.h>
#include<stdlib.h>
#include<math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000

typedef struct {
    double x, y;
} Point;

void draw_point(int x, int y, int color) {
    printf("%d,%d:%d\n", x, y, color);
}

void draw_line(int x1, int y1, int x2, int y2, int color) {
    printf("%d,%d %d,%d:%d\n", x1, y1, x2, y2, color);
}

void fractal(int x1, int y1, int x2, int y2, int color) {
    int dx = x2 - x1;
    int dy = y2 - y1;
    int steps = 0;
    int px = x1;
    int py = y1;

    while (steps < MAX_ITERATIONS) {
        int nx = px + dx / 2;
        int ny = py + dy / 2;

        if (nx == x2 && ny == y2) {
            draw_point(nx, ny, color);
            break;
        }

        double r = rand() / (double)RAND_MAX;
        if (r < 0.5) {
            px = nx;
            py = ny;
        } else {
            px = x1 + dx / 2;
            py = y1 + dy / 2;
        }

        ++steps;
    }
}

int main() {
    srand(time(NULL));

    printf("<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n");
    printf("<svg xmlns=\"http://www.w3.org/2000/svg\" version=\"1.1\" width=\"%d\" height=\"%d\">\n", WIDTH, HEIGHT);

    int x1 = 0;
    int y1 = HEIGHT / 2;
    int x2 = WIDTH;
    int y2 = HEIGHT / 2;

    fractal(x1, y1, x2, y2, 0xff0000);

    printf("</svg>\n");

    return 0;
}