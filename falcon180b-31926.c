//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100
#define MAX_DEPTH 10

typedef struct {
    int x, y;
    int depth;
} Point;

void draw_line(int x1, int y1, int x2, int y2) {
    for (int i = 0; i < MAX_DEPTH; i++) {
        if (i == MAX_DEPTH - 1) {
            printf("\033[31m");
        } else if (i == 0) {
            printf("\033[32m");
        } else {
            printf("\033[33m");
        }
        printf("*");
        if (i == MAX_DEPTH - 1) {
            printf("\033[0m");
        }
    }
}

void generate_tree(int x, int y, int depth) {
    if (depth == 0) {
        printf("\033[32m");
        printf("*");
        printf("\033[0m");
        return;
    }
    int angle = rand() % 360;
    int new_x = x + cos(angle) * (depth * 10);
    int new_y = y + sin(angle) * (depth * 10);
    generate_tree(new_x, new_y, depth - 1);
    draw_line(x, y, new_x, new_y);
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            generate_tree(i * 10, j * 10, MAX_DEPTH - 1);
        }
        printf("\n");
    }
    return 0;
}