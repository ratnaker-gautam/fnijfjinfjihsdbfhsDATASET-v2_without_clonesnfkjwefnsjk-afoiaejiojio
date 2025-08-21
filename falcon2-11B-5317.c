//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <string.h>
#include <assert.h>
#include <math.h>

void printMaze(int maze[][100], int size) {
    for(int i = 0; i < size; i++){
        for(int j = 0; j < size; j++){
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }
}

int isValid(int maze[][100], int i, int j, int size) {
    if(i < 0 || i >= size || j < 0 || j >= size) {
        return false;
    }
    if(maze[i][j] == 1) {
        return false;
    }
    return true;
}

void dfs(int maze[][100], int i, int j, int size) {
    if(i < 0 || i >= size || j < 0 || j >= size || maze[i][j] == 1) {
        return;
    }
    maze[i][j] = 1;
    dfs(maze, i+1, j, size);
    dfs(maze, i-1, j, size);
    dfs(maze, i, j+1, size);
    dfs(maze, i, j-1, size);
}

void generateMaze(int maze[][100], int size) {
    int i, j;
    srand(time(NULL));
    for(i = 0; i < size; i++){
        for(j = 0; j < size; j++){
            if(rand() % 2 == 0) {
                maze[i][j] = 1;
                dfs(maze, i, j, size);
            }
        }
    }
}

int main() {
    int size = 20;
    int maze[size][size];
    generateMaze(maze, size);
    printMaze(maze, size);
    return 0;
}