//GEMINI-pro DATASET v1.0 Category: Data structures visualization ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

char grid[WIDTH][HEIGHT];

void init_grid() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j] = ' ';
        }
    }
}

void draw_grid() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

void set_cell(int x, int y, char c) {
    grid[x][y] = c;
}

void draw_line(int x1, int y1, int x2, int y2) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = (x2 - x1) / dx;
    int sy = (y2 - y1) / dy;
    int err = dx - dy;

    while (x1 != x2 || y1 != y2) {
        set_cell(x1, y1, '*');
        int e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            x1 += sx;
        }
        if (e2 < dx) {
            err += dx;
            y1 += sy;
        }
    }
}

void draw_circle(int x, int y, int radius) {
    int x0 = x;
    int y0 = y;
    int x1 = x + radius;
    int y1 = y;
    int dx = x1 - x0;
    int dy = y1 - y0;
    int err = dx - dy;

    while (x0 != x1 || y0 != y1) {
        set_cell(x0, y0, '*');
        set_cell(x0, y1, '*');
        set_cell(x1, y0, '*');
        set_cell(x1, y1, '*');
        int e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            x0++;
        }
        if (e2 < dx) {
            err += dx;
            y0++;
        }
    }
}

void draw_rectangle(int x1, int y1, int x2, int y2) {
    for (int i = x1; i <= x2; i++) {
        set_cell(i, y1, '*');
        set_cell(i, y2, '*');
    }
    for (int j = y1; j <= y2; j++) {
        set_cell(x1, j, '*');
        set_cell(x2, j, '*');
    }
}

void draw_triangle(int x1, int y1, int x2, int y2, int x3, int y3) {
    draw_line(x1, y1, x2, y2);
    draw_line(x2, y2, x3, y3);
    draw_line(x3, y3, x1, y1);
}

int main() {
    srand(time(NULL));

    init_grid();

    // Draw a random number of lines
    for (int i = 0; i < rand() % 10; i++) {
        int x1 = rand() % WIDTH;
        int y1 = rand() % HEIGHT;
        int x2 = rand() % WIDTH;
        int y2 = rand() % HEIGHT;
        draw_line(x1, y1, x2, y2);
    }

    // Draw a random number of circles
    for (int i = 0; i < rand() % 10; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        int radius = rand() % 10;
        draw_circle(x, y, radius);
    }

    // Draw a random number of rectangles
    for (int i = 0; i < rand() % 10; i++) {
        int x1 = rand() % WIDTH;
        int y1 = rand() % HEIGHT;
        int x2 = rand() % WIDTH;
        int y2 = rand() % HEIGHT;
        draw_rectangle(x1, y1, x2, y2);
    }

    // Draw a random number of triangles
    for (int i = 0; i < rand() % 10; i++) {
        int x1 = rand() % WIDTH;
        int y1 = rand() % HEIGHT;
        int x2 = rand() % WIDTH;
        int y2 = rand() % HEIGHT;
        int x3 = rand() % WIDTH;
        int y3 = rand() % HEIGHT;
        draw_triangle(x1, y1, x2, y2, x3, y3);
    }

    draw_grid();

    return 0;
}