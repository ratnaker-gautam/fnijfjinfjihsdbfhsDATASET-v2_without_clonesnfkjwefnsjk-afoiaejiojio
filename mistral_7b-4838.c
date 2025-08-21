//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10

typedef struct {
    int x, y;
} point;

bool grid[HEIGHT][WIDTH];

void print_grid() {
    int i, j;
    printf("+----");
    for (i = 0; i < WIDTH; i++) {
        printf("--------");
    }
    printf("-\n");
    for (i = 0; i < HEIGHT; i++) {
        printf("| %2d ", i);
        for (j = 0; j < WIDTH; j++) {
            printf("%c| ", grid[i][j] ? "#" : ".");
        }
        printf("|\n");
        if (i < HEIGHT - 1) {
            printf("+----");
            for (j = 0; j < WIDTH; j++) {
                printf("--------");
            }
            printf("-\n");
        }
    }
}

void randomize_grid() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void mark_cells(int x, int y) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        return;
    }
    if (grid[y][x]) {
        return;
    }
    grid[y][x] = true;
    mark_cells(x + 1, y);
    mark_cells(x - 1, y);
    mark_cells(x, y + 1);
    mark_cells(x, y - 1);
}

int main() {
    int i, j;
    point p;
    bool percolated = false;

    randomize_grid();
    print_grid();

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (grid[i][j]) {
                p.x = j;
                p.y = i;
                mark_cells(p.x, p.y);
                percolated = true;
                break;
            }
        }
        if (percolated) {
            break;
        }
    }

    print_grid();

    return 0;
}