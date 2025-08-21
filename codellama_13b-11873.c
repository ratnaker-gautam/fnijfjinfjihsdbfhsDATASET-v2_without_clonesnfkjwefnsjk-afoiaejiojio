//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: statistical
// Procedurally Generated Maze in C
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10

// Define the type for the grid
typedef struct {
    int x;
    int y;
} cell_t;

// Define the grid
cell_t grid[WIDTH][HEIGHT];

// Initialize the grid
void init_grid() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j].x = i;
            grid[i][j].y = j;
        }
    }
}

// Generate a random number between min and max
int rand_range(int min, int max) {
    return min + (rand() % (max - min + 1));
}

// Generate a random direction
int rand_dir() {
    return rand_range(0, 3);
}

// Move a cell in a random direction
void move_cell(cell_t* cell) {
    int dir = rand_dir();
    switch (dir) {
        case 0: // Up
            cell->y--;
            break;
        case 1: // Right
            cell->x++;
            break;
        case 2: // Down
            cell->y++;
            break;
        case 3: // Left
            cell->x--;
            break;
    }
}

// Generate a random path for a cell
void gen_path(cell_t* cell) {
    int count = rand_range(5, 10);
    for (int i = 0; i < count; i++) {
        move_cell(cell);
    }
}

// Generate the maze
void gen_maze() {
    init_grid();
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        cell_t* cell = &grid[rand_range(0, WIDTH - 1)][rand_range(0, HEIGHT - 1)];
        gen_path(cell);
    }
}

// Print the maze
void print_maze() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%c ", grid[i][j].x == 0 || grid[i][j].y == 0 ? '#' : ' ');
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    gen_maze();
    print_maze();
    return 0;
}