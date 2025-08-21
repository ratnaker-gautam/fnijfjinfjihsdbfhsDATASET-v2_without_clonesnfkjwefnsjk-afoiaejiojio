//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

// function to print the maze
void printMaze(char maze[ROWS][COLS]) {
    int i, j;
    for(i=0; i<ROWS; i++) {
        for(j=0; j<COLS; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

// function to generate a random maze
void generateMaze(char maze[ROWS][COLS]) {
    int i, j;
    for(i=0; i<ROWS; i++) {
        for(j=0; j<COLS; j++) {
            maze[i][j] = rand() % 2 == 0? '.' : '#';
        }
    }
}

// function to find the path using depth first search algorithm
void dfs(char maze[ROWS][COLS], int x, int y, char path[ROWS][COLS]) {
    path[y][x] = '*';
    if(x > 0 && maze[y][x-1] == '.')
        dfs(maze, x-1, y, path);
    if(x < COLS-1 && maze[y][x+1] == '.')
        dfs(maze, x+1, y, path);
    if(y > 0 && maze[y-1][x] == '.')
        dfs(maze, x, y-1, path);
    if(y < ROWS-1 && maze[y+1][x] == '.')
        dfs(maze, x, y+1, path);
}

int main() {
    srand(time(NULL));
    char maze[ROWS][COLS];
    char path[ROWS][COLS];
    generateMaze(maze);
    printf("Maze:\n");
    printMaze(maze);
    dfs(maze, 0, 0, path);
    printf("\nPath:\n");
    printMaze(path);
    return 0;
}