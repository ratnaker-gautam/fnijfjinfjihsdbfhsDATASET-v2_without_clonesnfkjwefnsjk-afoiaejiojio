//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_SIZE 10
#define WALL 1
#define FLOOR 0

int maze[MAZE_SIZE][MAZE_SIZE];

void generate_maze() {
    int i, j;
    for (i = 0; i < MAZE_SIZE; i++) {
        for (j = 0; j < MAZE_SIZE; j++) {
            maze[i][j] = WALL;
        }
    }
    int x = 0, y = 0;
    int dx[4] = {0, 1, 0, -1};
    int dy[4] = {1, 0, -1, 0};
    srand(time(NULL));
    while (x != MAZE_SIZE - 1 || y != MAZE_SIZE - 1) {
        int choice = rand() % 4;
        int new_x = x + dx[choice];
        int new_y = y + dy[choice];
        if (new_x >= 0 && new_x < MAZE_SIZE && new_y >= 0 && new_y < MAZE_SIZE && maze[new_x][new_y] == WALL) {
            maze[x][y] = FLOOR;
            maze[new_x][new_y] = FLOOR;
            x = new_x;
            y = new_y;
        }
    }
}

void print_maze() {
    int i, j;
    for (i = 0; i < MAZE_SIZE; i++) {
        for (j = 0; j < MAZE_SIZE; j++) {
            if (maze[i][j] == WALL) {
                printf("██");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

int main() {
    generate_maze();
    print_maze();
    return 0;
}