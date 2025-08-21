//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to create a maze
void generateMaze(int maze[10][10], int width, int height, int startX, int startY) {
    srand(time(NULL)); // Seed the random number generator

    // Initialize the maze
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            maze[i][j] = 0;
        }
    }

    // Connect the start and end positions
    maze[startY][startX] = 1;
    maze[height - 1][width - 1] = 2;

    // Create walls
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            int x = rand() % (j + 1);
            int y = rand() % (i + 1);
            if (x!= j || y!= i) {
                maze[i][j] = maze[i][j] || maze[y][x];
            }
        }
    }
}

// Function to print the maze
void printMaze(int maze[10][10], int width, int height) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (maze[i][j] == 1) {
                printf("S\t");
            } else if (maze[i][j] == 2) {
                printf("E\t");
            } else {
                printf("*\t");
            }
        }
        printf("\n");
    }
}

int main() {
    int maze[10][10] = {0};
    int width = 10;
    int height = 10;
    int startX = 5;
    int startY = 5;

    generateMaze(maze, width, height, startX, startY);
    printMaze(maze, width, height);

    return 0;
}