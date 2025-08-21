//MISTRAL-7B DATASET v1.0 Category: Data structures visualization ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>

#define WIDTH 50
#define HEIGHT 15
#define SIZE (WIDTH * HEIGHT)

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point top_left;
    char data[SIZE];
} Matrix;

void print_matrix(Matrix *matrix) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("\033[%d;%dH%c", i + matrix->top_left.y, j + matrix->top_left.x, matrix->data[i * WIDTH + j]);
        }
        printf("\033[%d;%dH\n", i + matrix->top_left.y, WIDTH + matrix->top_left.x);
    }
}

void set_pixel(Matrix *matrix, int x, int y, char value) {
    matrix->data[y * WIDTH + x] = value;
}

void draw_line(Matrix *matrix, Point start, Point end, char color) {
    int dx = abs(end.x - start.x), sx = start.x < end.x ? 1 : -1;
    int dy = abs(end.y - start.y), sy = start.y < end.y ? 1 : -1;

    int err = dx > dy ? dx : -dy, e2;

    set_pixel(matrix, start.x, start.y, color);

    while (start.x != end.x || start.y != end.y) {
        e2 = 2 * err;

        if (err > -dx) {
            err -= dx;
            start.x += sx;
        }

        if (err < dy) {
            err += dy;
            start.y += sy;
        }

        set_pixel(matrix, start.x, start.y, color);
    }
}

int main() {
    Matrix matrix;
    Point start, end;

    matrix.top_left.x = 1, matrix.top_left.y = 1;

    memset(matrix.data, ' ', SIZE);

    start.x = 10, start.y = 3;
    end.x = 25, end.y = 12;

    draw_line(&matrix, start, end, 'O');

    print_matrix(&matrix);

    return 0;
}