//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10
#define START_X 0
#define START_Y 0
#define END_X 9
#define END_Y 9

int maze[ROWS][COLS];
int path[ROWS][COLS];

void initMaze() {
    int i, j;
    for(i=0; i<ROWS; i++) {
        for(j=0; j<COLS; j++) {
            maze[i][j] = 1;
        }
    }
    maze[0][0] = 0;
    maze[ROWS-1][COLS-1] = 0;
}

void printMaze() {
    int i, j;
    for(i=0; i<ROWS; i++) {
        for(j=0; j<COLS; j++) {
            if(maze[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void printPath() {
    int i, j;
    for(i=0; i<ROWS; i++) {
        for(j=0; j<COLS; j++) {
            if(path[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void dfs(int x, int y) {
    int i, j;
    path[x][y] = 1;
    if(x < END_X && maze[x+1][y] == 1) {
        dfs(x+1, y);
    }
    if(y < END_Y && maze[x][y+1] == 1) {
        dfs(x, y+1);
    }
    if(x > START_X && maze[x-1][y] == 1) {
        dfs(x-1, y);
    }
    if(y > START_Y && maze[x][y-1] == 1) {
        dfs(x, y-1);
    }
}

int main() {
    srand(time(NULL));
    int i, j;
    initMaze();
    dfs(START_X, START_Y);
    printMaze();
    printPath();
    return 0;
}