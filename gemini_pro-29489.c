//GEMINI-pro DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point pos;
    int size;
    int r, g, b;
} Rect;


void init_rect(Rect *rect, int x, int y, int size, int r, int g, int b) {
    rect->pos.x = x;
    rect->pos.y = y;
    rect->size = size;
    rect->r = r;
    rect->g = g;
    rect->b = b;
}

void draw_rect(Rect *rect) {
    for (int i = rect->pos.x; i < rect->pos.x + rect->size; i++) {
        for (int j = rect->pos.y; j < rect->pos.y + rect->size; j++) {
            printf("\033[48;2;%d;%d;%dm  ", rect->r, rect->g, rect->b);
        }
        printf("\n");
    }
}



int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Create an array of rectangles
    Rect rects[100];

    // Initialize the rectangles
    for (int i = 0; i < 100; i++) {
        init_rect(&rects[i], rand() % WIDTH, rand() % HEIGHT, rand() % 10 + 1, rand() % 256, rand() % 256, rand() % 256);
    }

    // Draw the rectangles
    for (int i = 0; i < 100; i++) {
        draw_rect(&rects[i]);
    }
}