//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

#define SIZE 10

int maze[SIZE][SIZE];
int visited[SIZE][SIZE] = {0};

void init_maze() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            maze[i][j] = rand() % 2;
        }
    }
}

void print_maze() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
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
    if (x > 0 && maze[x-1][y] == 0 &&!visited[x-1][y]) {
        dfs(x-1, y);
    }
    if (x < SIZE-1 && maze[x+1][y] == 0 &&!visited[x+1][y]) {
        dfs(x+1, y);
    }
    if (y > 0 && maze[x][y-1] == 0 &&!visited[x][y-1]) {
        dfs(x, y-1);
    }
    if (y < SIZE-1 && maze[x][y+1] == 0 &&!visited[x][y+1]) {
        dfs(x, y+1);
    }
}

int main() {
    init_maze();
    print_maze();
    dfs(0, 0);
    return 0;
}