//MISTRAL-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <unistd.h>
#include <string.h>

typedef struct {
    size_t x, y;
    bool visited;
} Cell;

const size_t WIDTH = 31, HEIGHT = 16;

void maze_generate(size_t x, size_t y, Cell grid[WIDTH][HEIGHT]);
void visit_neighbors(size_t x, size_t y, Cell grid[WIDTH][HEIGHT]);
size_t random_range(size_t min, size_t max);
void print_maze(const Cell grid[WIDTH][HEIGHT]);

int main() {
    srand(time(NULL));

    Cell maze[WIDTH][HEIGHT];

    for (size_t i = 0; i < WIDTH; ++i) {
        for (size_t j = 0; j < HEIGHT; ++j) {
            maze[i][j].x = i;
            maze[i][j].y = j;
            maze[i][j].visited = false;
        }
    }

    maze_generate(1, 1, maze);
    print_maze(maze);

    return 0;
}

void maze_generate(size_t x, size_t y, Cell grid[WIDTH][HEIGHT]) {
    grid[x][y].visited = true;

    visit_neighbors(x, y, grid);
}

void visit_neighbors(size_t x, size_t y, Cell grid[WIDTH][HEIGHT]) {
    size_t neighbors[4][2] = {
        {x - 2, y},
        {x + 2, y},
        {x, y - 2},
        {x, y + 2}
    };

    for (size_t i = 0; i < 4; ++i) {
        size_t nx = neighbors[i][0], ny = neighbors[i][1];

        if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && !grid[nx][ny].visited) {
            maze_generate(nx, ny, grid);
            grid[x][y].x ^= (1 << (i + 1)); // mark the connection
        }
    }
}

size_t random_range(size_t min, size_t max) {
    return (rand() % (max - min + 1)) + min;
}

void print_maze(const Cell grid[WIDTH][HEIGHT]) {
    for (size_t i = 0; i < WIDTH; ++i) {
        for (size_t j = 0; j < HEIGHT; ++j) {
            printf(grid[i][j].x & (1 << (j % 2 + 1)) ? " ██" : " ██ "); // print wall or path based on the connection bitmask
        }
        putchar('\n');
    }
}