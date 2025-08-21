//LLAMA2-13B DATASET v1.0 Category: Image Editor ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 640
#define HEIGHT 480

typedef struct {
    int x, y;
    char color;
} Pixel;

Pixel pixels[WIDTH * HEIGHT];

void clear() {
    int i;
    for (i = 0; i < WIDTH * HEIGHT; i++) {
        pixels[i].color = 0;
    }
}

void set_pixel(int x, int y, char color) {
    pixels[x + y * WIDTH].color = color;
}

void draw_line(int x1, int y1, int x2, int y2, char color) {
    int x = x1, y = y1;
    while (x <= x2 && y <= y2) {
        set_pixel(x, y, color);
        x++;
    }
}

void draw_rectangle(int x, int y, int w, int h, char color) {
    draw_line(x, y, x + w, y, color);
    draw_line(x, y + h, x + w, y + h, color);
    draw_line(x, y, x, y + h, color);
    draw_line(x + w, y, x + w, y + h, color);
}

void draw_circle(int x, int y, int radius, char color) {
    int x1 = x - radius;
    int y1 = y - radius;
    int x2 = x + radius;
    int y2 = y + radius;
    draw_line(x1, y1, x2, y2, color);
    draw_line(x1, y2, x2, y1, color);
}

void main() {
    srand(time(NULL));
    clear();

    // Draw some random pixels
    int i;
    for (i = 0; i < 100; i++) {
        int x = WIDTH / 2 + (rand() % WIDTH) - (WIDTH / 2);
        int y = HEIGHT / 2 + (rand() % HEIGHT) - (HEIGHT / 2);
        char color = (rand() % 2) ? 1 : 0;
        set_pixel(x, y, color);
    }

    // Draw some random shapes
    for (i = 0; i < 10; i++) {
        int x = WIDTH / 2 + (rand() % WIDTH) - (WIDTH / 2);
        int y = HEIGHT / 2 + (rand() % HEIGHT) - (HEIGHT / 2);
        int w = (rand() % 10) + 1;
        int h = (rand() % 10) + 1;
        char color = (rand() % 2) ? 1 : 0;
        draw_rectangle(x, y, w, h, color);
    }

    // Draw some random circles
    for (i = 0; i < 5; i++) {
        int x = WIDTH / 2 + (rand() % WIDTH) - (WIDTH / 2);
        int y = HEIGHT / 2 + (rand() % HEIGHT) - (HEIGHT / 2);
        int radius = (rand() % 5) + 1;
        char color = (rand() % 2) ? 1 : 0;
        draw_circle(x, y, radius, color);
    }

    // Draw some random lines
    for (i = 0; i < 10; i++) {
        int x1 = WIDTH / 2 + (rand() % WIDTH) - (WIDTH / 2);
        int y1 = HEIGHT / 2 + (rand() % HEIGHT) - (HEIGHT / 2);
        int x2 = x1 + (rand() % WIDTH) - x1;
        int y2 = y1 + (rand() % HEIGHT) - y1;
        char color = (rand() % 2) ? 1 : 0;
        draw_line(x1, y1, x2, y2, color);
    }

    // Display the image
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        if (pixels[i].color) {
            printf("#");
        } else {
            printf(" ");
        }
    }
    printf("\n");
}