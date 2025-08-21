//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

// Define the dimensions of the maze
#define ROWS 20
#define COLS 20

// Function to print the maze
void printMaze(int maze[][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (maze[i][j] == 1) {
                printf("#");
            } else if (maze[i][j] == 0) {
                printf(".");
            }
        }
        printf("\n");
    }
}

// Function to generate the maze
void generateMaze(int maze[][COLS]) {
    // Initialize the maze with all open spaces
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            maze[i][j] = 0;
        }
    }

    // Start with a random cell as the starting point
    int startX = rand() % COLS;
    int startY = rand() % ROWS;
    maze[startY][startX] = 1;

    // Add walls to the maze until it is completely closed off
    int currentX = startX;
    int currentY = startY;
    int numWalls = 0;
    while (numWalls < COLS * ROWS - 1) {
        // Add a wall in one of the eight directions
        int dir = rand() % 8;
        switch (dir) {
            case 0:
                maze[currentY][currentX] = 1;
                currentX += 1;
                break;
            case 1:
                maze[currentY][currentX] = 1;
                currentX -= 1;
                break;
            case 2:
                maze[currentY][currentX] = 1;
                currentY += 1;
                break;
            case 3:
                maze[currentY][currentX] = 1;
                currentY -= 1;
                break;
            case 4:
                maze[currentY][currentX] = 1;
                currentX += 1;
                currentY += 1;
                break;
            case 5:
                maze[currentY][currentX] = 1;
                currentX -= 1;
                currentY += 1;
                break;
            case 6:
                maze[currentY][currentX] = 1;
                currentX += 1;
                currentY -= 1;
                break;
            case 7:
                maze[currentY][currentX] = 1;
                currentX -= 1;
                currentY -= 1;
                break;
        }

        // Increment the number of walls
        numWalls++;

        // If the current cell is the starting point, add a new starting point
        if (maze[currentY][currentX] == 1) {
            startX = rand() % COLS;
            startY = rand() % ROWS;
            maze[startY][startX] = 1;
        }
    }
}

// Main function
int main() {
    int maze[ROWS][COLS];

    // Generate the maze
    generateMaze(maze);

    // Print the maze
    printMaze(maze);

    return 0;
}