//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAZE_SIZE 32

typedef struct {
    int x;
    int y;
} point;

int maze[MAZE_SIZE][MAZE_SIZE];
int visited[MAZE_SIZE][MAZE_SIZE];
int path[MAZE_SIZE * MAZE_SIZE * 2];
int path_len;
int start_x, start_y;
int end_x, end_y;

void init_maze() {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            maze[i][j] = 1;
            visited[i][j] = 0;
        }
    }
}

void print_maze() {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }
}

void generate_maze() {
    srand(time(NULL));

    int x = rand() % MAZE_SIZE;
    int y = rand() % MAZE_SIZE;

    path[path_len++] = x;
    path[path_len++] = y;

    visited[x][y] = 1;

    while (path_len < MAZE_SIZE * MAZE_SIZE * 2) {
        int directions[4];
        int num_directions = 0;

        if (x > 0 && !visited[x - 1][y]) {
            directions[num_directions++] = 0;
        }
        if (y > 0 && !visited[x][y - 1]) {
            directions[num_directions++] = 1;
        }
        if (x < MAZE_SIZE - 1 && !visited[x + 1][y]) {
            directions[num_directions++] = 2;
        }
        if (y < MAZE_SIZE - 1 && !visited[x][y + 1]) {
            directions[num_directions++] = 3;
        }

        if (num_directions == 0) {
            x = path[path_len - 2];
            y = path[path_len - 1];
            path_len -= 2;
        } else {
            int direction = directions[rand() % num_directions];

            switch (direction) {
                case 0:
                    maze[x][y] &= ~1;
                    maze[x - 1][y] &= ~4;
                    x--;
                    break;
                case 1:
                    maze[x][y] &= ~2;
                    maze[x][y - 1] &= ~8;
                    y--;
                    break;
                case 2:
                    maze[x][y] &= ~4;
                    maze[x + 1][y] &= ~1;
                    x++;
                    break;
                case 3:
                    maze[x][y] &= ~8;
                    maze[x][y + 1] &= ~2;
                    y++;
                    break;
            }

            path[path_len++] = x;
            path[path_len++] = y;

            visited[x][y] = 1;
        }
    }
}

void set_start_and_end() {
    int x = rand() % MAZE_SIZE;
    int y = rand() % MAZE_SIZE;

    while (maze[x][y] != 1) {
        x = rand() % MAZE_SIZE;
        y = rand() % MAZE_SIZE;
    }

    start_x = x;
    start_y = y;

    x = rand() % MAZE_SIZE;
    y = rand() % MAZE_SIZE;

    while (maze[x][y] != 1) {
        x = rand() % MAZE_SIZE;
        y = rand() % MAZE_SIZE;
    }

    end_x = x;
    end_y = y;
}

void print_path() {
    for (int i = 0; i < path_len; i += 2) {
        printf("(%d, %d) ", path[i], path[i + 1]);
    }
    printf("\n");
}

int main() {
    init_maze();
    generate_maze();
    set_start_and_end();
    print_maze();
    printf("Start: (%d, %d)\n", start_x, start_y);
    printf("End: (%d, %d)\n", end_x, end_y);
    print_path();
    return 0;
}