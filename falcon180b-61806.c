//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 80
#define COLS 100
#define MAX_VALUE 999999

typedef struct {
    int x, y;
} Point;

void draw_pixel(int x, int y) {
    printf("\033[%d;%dH", y, x);
}

void draw_rectangle(int x1, int y1, int x2, int y2) {
    for (int i = x1; i <= x2; i++) {
        for (int j = y1; j <= y2; j++) {
            draw_pixel(i, j);
        }
    }
}

void draw_fibonacci_rectangle(int x1, int y1, int x2, int y2, int max_value) {
    for (int i = x1; i <= x2; i++) {
        for (int j = y1; j <= y2; j++) {
            int value = rand() % max_value;
            if (value == 0) {
                draw_pixel(i, j);
            }
        }
    }
}

int main() {
    srand(time(NULL));

    int rows = ROWS;
    int cols = COLS;
    int max_value = MAX_VALUE;

    printf("\033[2J"); // clear screen

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            draw_fibonacci_rectangle(i, j, i + 1, j + 1, max_value);
        }
    }

    printf("\033[H"); // move cursor to top left corner

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf(" ");
        }
        printf("\n");
    }

    return 0;
}