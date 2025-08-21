//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

// Sherlock Holmes' Maze Generation Algorithm
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create the maze
    int maze[MAZE_HEIGHT][MAZE_WIDTH];
    for (int i = 0; i < MAZE_HEIGHT; i++) {
        for (int j = 0; j < MAZE_WIDTH; j++) {
            maze[i][j] = 0;
        }
    }

    // Create the starting and ending points
    int startX = rand() % MAZE_WIDTH;
    int startY = rand() % MAZE_HEIGHT;
    int endX = rand() % MAZE_WIDTH;
    int endY = rand() % MAZE_HEIGHT;

    // Generate the maze
    while (startX != endX || startY != endY) {
        // Choose a random direction to move
        int direction = rand() % 4;

        // Move in that direction
        switch (direction) {
            case 0: // Up
                if (startY > 0) {
                    startY--;
                }
                break;
            case 1: // Down
                if (startY < MAZE_HEIGHT - 1) {
                    startY++;
                }
                break;
            case 2: // Left
                if (startX > 0) {
                    startX--;
                }
                break;
            case 3: // Right
                if (startX < MAZE_WIDTH - 1) {
                    startX++;
                }
                break;
        }

        // Mark the cell as visited
        maze[startY][startX] = 1;
    }

    // Print the maze
    for (int i = 0; i < MAZE_HEIGHT; i++) {
        for (int j = 0; j < MAZE_WIDTH; j++) {
            if (maze[i][j] == 0) {
                printf("#");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }

    return 0;
}