//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

int maze[MAX_SIZE][MAX_SIZE];
int visited[MAX_SIZE][MAX_SIZE];

void init_maze() {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            maze[i][j] = rand() % 2;
            visited[i][j] = 0;
        }
    }
}

void print_maze() {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            if (maze[i][j] == 0) {
                printf(" ");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}

void dfs(int x, int y) {
    int i, j;
    visited[x][y] = 1;
    if (x > 0 && maze[x - 1][y] == 0 &&!visited[x - 1][y]) {
        dfs(x - 1, y);
    }
    if (y > 0 && maze[x][y - 1] == 0 &&!visited[x][y - 1]) {
        dfs(x, y - 1);
    }
    if (x < MAX_SIZE - 1 && maze[x + 1][y] == 0 &&!visited[x + 1][y]) {
        dfs(x + 1, y);
    }
    if (y < MAX_SIZE - 1 && maze[x][y + 1] == 0 &&!visited[x][y + 1]) {
        dfs(x, y + 1);
    }
}

int main() {
    int i, j;
    init_maze();
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            if (maze[i][j] == 0) {
                dfs(i, j);
            }
        }
    }
    print_maze();
    return 0;
}