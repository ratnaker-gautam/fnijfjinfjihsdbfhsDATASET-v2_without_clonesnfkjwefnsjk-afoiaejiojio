//GEMINI-pro DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
    int x;
    int y;
} point;

point* next_point(point* p, bool* changed) {
    if (p->x == 0) {
        p->x = 1;
        p->y = 1;
        *changed = true;
    } else if (p->y == 0) {
        p->y = 1;
        *changed = true;
    } else {
        p->y = 0;
        *changed = false;
    }
    return p;
}

void draw(point* p, char* screen) {
    screen[p->y * WIDTH + p->x] = '*';
}

int main(void) {
    char screen[HEIGHT * WIDTH] = {0};
    point p = {0, 0};
    bool changed = true;

    while (true) {
        next_point(&p, &changed);
        draw(&p, screen);
        if (!changed) {
            break;
        }
    }

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(screen[y * WIDTH + x] ? screen[y * WIDTH + x] : ' ');
        }
        putchar('\n');
    }

    return 0;
}