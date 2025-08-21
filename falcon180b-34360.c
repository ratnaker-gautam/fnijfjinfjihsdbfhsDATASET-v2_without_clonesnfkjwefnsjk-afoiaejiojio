//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 50
#define MAX_ROOMS 50

typedef struct {
    int x, y;
} Point;

typedef struct {
    char symbol;
    int color;
} Cell;

Cell wall = {'#', 0};
Cell floor = {'.', 0};

void init_maze(Cell maze[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            maze[i][j] = floor;
        }
    }
}

int count_adjacent_walls(Cell maze[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    if (maze[y - 1][x].symbol == '#') count++;
    if (maze[y + 1][x].symbol == '#') count++;
    if (maze[y][x - 1].symbol == '#') count++;
    if (maze[y][x + 1].symbol == '#') count++;
    return count;
}

void carve_passage(Cell maze[HEIGHT][WIDTH], int x, int y) {
    maze[y][x] = floor;
}

void generate_maze(Cell maze[HEIGHT][WIDTH]) {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (maze[i][j].symbol == '.') {
                int count = count_adjacent_walls(maze, j, i);
                if (count == 1) {
                    carve_passage(maze, j, i);
                }
            }
        }
    }
}

void print_maze(Cell maze[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j].symbol);
        }
        printf("\n");
    }
}

int main() {
    Cell maze[HEIGHT][WIDTH];
    init_maze(maze);
    generate_maze(maze);
    print_maze(maze);
    return 0;
}