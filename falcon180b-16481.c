//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_ROOMS 50

typedef struct {
    int x, y;
    char ch;
    int visited;
} Cell;

Cell maze[HEIGHT][WIDTH];

void init_maze() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            maze[i][j].x = i;
            maze[i][j].y = j;
            maze[i][j].ch = '#';
            maze[i][j].visited = 0;
        }
    }
}

void generate_maze() {
    int start_x = rand() % HEIGHT;
    int start_y = rand() % WIDTH;

    Cell start_cell = {start_x, start_y, '.'};
    dfs_maze(&start_cell);
}

void dfs_maze(Cell* cell) {
    int x = cell->x;
    int y = cell->y;

    maze[x][y].visited = 1;

    int directions[4] = {0, 1, 0, -1};
    int rnd_dir = rand() % 4;

    while (rnd_dir < 4) {
        int new_x = x + directions[rnd_dir] * 2;
        int new_y = y + directions[rnd_dir] * 2;

        if (new_x >= 0 && new_x < HEIGHT && new_y >= 0 && new_y < WIDTH &&!maze[new_x][new_y].visited) {
            maze[new_x][new_y].visited = 1;
            maze[new_x][new_y].ch = '.';

            Cell new_cell = {new_x, new_y, '.'};
            dfs_maze(&new_cell);
        }

        rnd_dir++;
    }
}

void print_maze() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j].ch);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    init_maze();
    generate_maze();
    print_maze();

    return 0;
}