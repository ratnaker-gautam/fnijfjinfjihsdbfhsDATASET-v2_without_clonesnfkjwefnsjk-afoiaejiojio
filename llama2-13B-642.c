//LLAMA2-13B DATASET v1.0 Category: Image Editor ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define WIDTH 640
#define HEIGHT 480
#define MAX_COLORS 256

typedef struct {
    int x, y;
    int color;
} Pixel;

Pixel pixels[WIDTH * HEIGHT];

void init() {
    int i, j;
    for (i = 0; i < WIDTH * HEIGHT; i++) {
        pixels[i].x = i % WIDTH;
        pixels[i].y = i / WIDTH;
        pixels[i].color = rand() % MAX_COLORS;
    }
}

void draw_line(int x1, int y1, int x2, int y2) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int step_x, step_y;

    if (dx > dy) {
        step_x = 1;
        step_y = dx / dy;
    } else {
        step_x = dx / dy;
        step_y = 1;
    }

    for (int i = 0; i < dx; i++) {
        pixels[x1 + i * step_x].color = pixels[x1 + i * step_x].color ^ pixels[x2 + i * step_x].color;
    }
}

void draw_rect(int x, int y, int width, int height) {
    draw_line(x, y, x + width, y);
    draw_line(x, y + height, x + width, y + height);
    draw_line(x, y, x, y + height);
    draw_line(x + width, y, x + width, y + height);
}

void draw_circle(int x, int y, int radius) {
    int fx, fy, dx, dy;

    fx = x - radius;
    fy = y - radius;
    dx = x + radius;
    dy = y + radius;

    if (fx < 0) {
        fx = 0;
    } else if (dx > WIDTH) {
        dx = WIDTH;
    }

    if (fy < 0) {
        fy = 0;
    } else if (dy > HEIGHT) {
        dy = HEIGHT;
    }

    for (int i = fx; i <= dx; i++) {
        for (int j = fy; j <= dy; j++) {
            pixels[i + j * WIDTH].color = pixels[i + j * WIDTH].color ^ pixels[i - j * WIDTH].color;
        }
    }
}

void main() {
    init();

    while (1) {
        int key = getchar();

        if (key == 'q') {
            break;
        }

        if (key == 'w') {
            draw_rect(0, 0, WIDTH / 2, HEIGHT / 2);
        } else if (key == 'e') {
            draw_rect(WIDTH / 2, 0, WIDTH / 2, HEIGHT / 2);
        } else if (key == 'r') {
            draw_rect(0, HEIGHT / 2, WIDTH / 2, HEIGHT / 2);
        } else if (key == 't') {
            draw_rect(WIDTH / 2, HEIGHT / 2, WIDTH / 2, HEIGHT / 2);
        } else if (key == 'c') {
            draw_circle(WIDTH / 2, HEIGHT / 2, 32);
        } else if (key == 'a') {
            draw_circle(0, 0, 32);
        }

        for (int i = 0; i < WIDTH * HEIGHT; i++) {
            printf("%d ", pixels[i].color);
        }
        printf("\n");
    }
}