//MISTRAL-7B DATASET v1.0 Category: Game of Life ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 64
#define HEIGHT 64
#define GRID_SIZE (WIDTH * HEIGHT)

typedef struct {
    int x, y;
} Point;

typedef struct {
    bool alive;
    Point position;
} Cell;

Cell grid[WIDTH][HEIGHT];
Point neighbors[8] = {
    {-1, -1}, {-1, 0}, {-1, 1}, {0, -1}, {0, 1}, {1, -1}, {1, 0}, {1, 1}
};

void print_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            Cell cell = grid[j][i];
            printf(cell.alive ? "#" : ".");
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = 0; i < 8; i++) {
        int nx = x + neighbors[i].x;
        int ny = y + neighbors[i].y;
        if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT) {
            if (grid[nx][ny].alive) {
                count++;
            }
        }
    }
    return count;
}

void update_grid() {
    Cell new_grid[WIDTH][HEIGHT];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            Cell current_cell = grid[j][i];
            int neighbors_count = count_neighbors(j, i);
            if (current_cell.alive) {
                new_grid[j][i].alive = (neighbors_count == 2 || neighbors_count == 3);
            } else {
                new_grid[j][i].alive = neighbors_count == 3;
            }
            new_grid[j][i].position = current_cell.position;
        }
    }
    memcpy(grid, new_grid, GRID_SIZE * sizeof(Cell));
}

int main() {
    srand(time(NULL));

    // Initialize random cells
    for (int i = 0; i < GRID_SIZE; i++) {
        if (rand() % 10 > 5) {
            int x = i % WIDTH;
            int y = i / WIDTH;
            grid[x][y].alive = true;
            grid[x][y].position = (Point){x, y};
        }
    }

    // Print initial state
    print_grid();

    for (int i = 0; i < 50; i++) {
        update_grid();
    }

    // Print final state
    print_grid();

    return 0;
}