//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

// Function to generate random maze
void generateMaze(char maze[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            maze[i][j] = rand() % 2? '.' : '#';
        }
    }

    // Set start and end points
    maze[0][0] = '.';
    maze[ROWS - 1][COLS - 1] = 'E';
}

// Function to print maze
void printMaze(char maze[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

// Function to find path using DFS
void dfs(char maze[ROWS][COLS], int x, int y, int destX, int destY) {
    if (x < 0 || x >= ROWS || y < 0 || y >= COLS || maze[x][y] == '#')
        return;

    if (x == destX && y == destY) {
        printf("Path found:\n");
        return;
    }

    maze[x][y] = '*';

    dfs(maze, x - 1, y, destX, destY);
    dfs(maze, x + 1, y, destX, destY);
    dfs(maze, x, y - 1, destX, destY);
    dfs(maze, x, y + 1, destX, destY);
}

// Main function
int main() {
    srand(time(NULL));

    char maze[ROWS][COLS];
    generateMaze(maze);
    printMaze(maze);

    int startX, startY, endX, endY;
    printf("Enter start coordinates (row and column): ");
    scanf("%d%d", &startX, &startY);
    printf("Enter end coordinates (row and column): ");
    scanf("%d%d", &endX, &endY);

    dfs(maze, startX, startY, endX, endY);

    return 0;
}