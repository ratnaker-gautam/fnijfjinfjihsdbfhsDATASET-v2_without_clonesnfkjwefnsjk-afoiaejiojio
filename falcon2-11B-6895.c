//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void generateMaze(int maze[100][100], int width, int height) {
    // Seed random number generator
    srand(time(0));
    
    // Initialize maze
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            maze[i][j] = 0;
        }
    }
    
    // Generate maze using recursive backtracking algorithm
    generateMazeHelper(maze, width, height, 0, 0);
}

void generateMazeHelper(int maze[100][100], int width, int height, int row, int col) {
    if (row == height - 1 && col == width - 1) {
        return;
    }
    
    if (row > height - 1 || col > width - 1) {
        return;
    }
    
    if (maze[row][col] == 1) {
        return;
    }
    
    maze[row][col] = 1;
    
    generateMazeHelper(maze, width, height, row + 1, col);
    generateMazeHelper(maze, width, height, row, col + 1);
}

int main() {
    int width = 10;
    int height = 10;
    
    int maze[100][100];
    generateMaze(maze, width, height);
    
    printf("Maze:\n");
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }
    
    return 0;
}