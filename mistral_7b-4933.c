//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10
#define SITES WIDTH * HEIGHT

typedef struct {
    int x, y;
} point;

bool is_valid(point p, int grid[WIDTH][HEIGHT]) {
    return p.x >= 0 && p.x < WIDTH && p.y >= 0 && p.y < HEIGHT && grid[p.x][p.y] == 0;
}

void print_grid(int grid[WIDTH][HEIGHT]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", grid[j][i]);
        }
        printf("\n");
    }
}

void connect(point source, int grid[WIDTH][HEIGHT]) {
    int dx[4] = {-1, 0, 1, 1};
    int dy[4] = {-1, 1, 1, 0};

    grid[source.x][source.y] = -1;

    for (int i = 0; i < 4; i++) {
        point neighbor = {source.x + dx[i], source.y + dy[i]};
        if (is_valid(neighbor, grid)) {
            grid[neighbor.x][neighbor.y] = -2;
            connect(neighbor, grid);
        }
    }
}

int main() {
    int grid[WIDTH][HEIGHT];
    point start;

    srand(time(NULL));

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[j][i] = rand() % 2;
        }
    }

    printf("Initial state:\n");
    print_grid(grid);

    start.x = rand() % WIDTH;
    start.y = rand() % HEIGHT;

    if (grid[start.x][start.y] == 1) {
        grid[start.x][start.y] = -1;
        connect(start, grid);
    }

    printf("\nFinal state:\n");
    print_grid(grid);

    return 0;
}