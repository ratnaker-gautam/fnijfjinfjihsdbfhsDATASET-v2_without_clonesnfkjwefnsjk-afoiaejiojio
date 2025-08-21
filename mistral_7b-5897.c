//MISTRAL-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 31
#define HEIGHT 21
#define VISITED -1

bool is_valid(int x, int y) {
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT;
}

void print_maze(int maze[WIDTH][HEIGHT]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            if (maze[j][i] == VISITED)
                printf("#");
            else
                printf(" ");
        }
        printf("\n");
    }
}

bool dfs_maze(int maze[WIDTH][HEIGHT], int x, int y) {
    maze[x][y] = VISITED;

    int directions[8][2] = {
        {-1, 0}, {1, 0}, {0, -1}, {0, 1},
        {-1, -1}, {1, -1}, {-1, 1}, {1, 1}
    };

    for (int i = 0; i < 8; ++i) {
        int new_x = x + directions[i][0];
        int new_y = y + directions[i][1];

        if (is_valid(new_x, new_y) && maze[new_x][new_y] != VISITED) {
            if (dfs_maze(maze, new_x, new_y)) {
                maze[x][y] = maze[new_x][new_y];
                return true;
            }
        }
    }

    return false;
}

int main() {
    srand(time(NULL));

    int maze[WIDTH][HEIGHT];
    for (int i = 0; i < WIDTH; ++i) {
        for (int j = 0; j < HEIGHT; ++j) {
            maze[i][j] = 0;
        }
    }

    int start_x = rand() % WIDTH;
    int start_y = rand() % HEIGHT;
    maze[start_x][start_y] = VISITED;

    dfs_maze(maze, start_x, start_y);

    printf("Generated Maze:\n");
    print_maze(maze);

    return 0;
}