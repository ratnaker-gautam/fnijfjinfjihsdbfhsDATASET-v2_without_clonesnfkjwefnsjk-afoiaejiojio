//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define NUM_PIXELS (WIDTH * HEIGHT)
#define NUM_SHAPES 4
#define SHAPE_SIZE 50
#define SHAPE_SPEED 4
#define SHAPE_COLOR 0xFF0000

typedef struct {
    int x;
    int y;
    int dx;
    int dy;
    int color;
} Shape;

Shape shapes[NUM_SHAPES];
unsigned int pixels[NUM_PIXELS];

void init() {
    srand(time(NULL));
    for (int i = 0; i < NUM_SHAPES; i++) {
        shapes[i].x = rand() % WIDTH;
        shapes[i].y = rand() % HEIGHT;
        shapes[i].dx = (rand() % 2 == 0)? SHAPE_SPEED : -SHAPE_SPEED;
        shapes[i].dy = (rand() % 2 == 0)? SHAPE_SPEED : -SHAPE_SPEED;
        shapes[i].color = SHAPE_COLOR;
    }
    for (int i = 0; i < NUM_PIXELS; i++) {
        pixels[i] = 0;
    }
}

void draw_shape(int x, int y, int color) {
    for (int i = 0; i < SHAPE_SIZE; i++) {
        for (int j = 0; j < SHAPE_SIZE; j++) {
            int px = x + i - SHAPE_SIZE / 2;
            int py = y + j - SHAPE_SIZE / 2;
            if (px >= 0 && px < WIDTH && py >= 0 && py < HEIGHT) {
                int index = py * WIDTH + px;
                pixels[index] |= color;
            }
        }
    }
}

void draw_shapes() {
    for (int i = 0; i < NUM_SHAPES; i++) {
        draw_shape(shapes[i].x, shapes[i].y, shapes[i].color);
    }
}

void update_shapes() {
    for (int i = 0; i < NUM_SHAPES; i++) {
        shapes[i].x += shapes[i].dx;
        shapes[i].y += shapes[i].dy;
        if (shapes[i].x < 0 || shapes[i].x >= WIDTH || shapes[i].y < 0 || shapes[i].y >= HEIGHT) {
            shapes[i].dx = -shapes[i].dx;
            shapes[i].dy = -shapes[i].dy;
        }
    }
}

void draw() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            int index = j * WIDTH + i;
            int color = pixels[index];
            printf("#%06X ", color);
        }
        printf("\n");
    }
}

int main() {
    init();
    while (1) {
        draw_shapes();
        update_shapes();
        draw();
        usleep(100000);
    }
    return 0;
}