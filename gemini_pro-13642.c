//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define MAZE_WIDTH  10
#define MAZE_HEIGHT 10

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create the maze array
    int maze[MAZE_HEIGHT][MAZE_WIDTH];

    // Initialize the maze array to all walls
    for (int i = 0; i < MAZE_HEIGHT; i++) {
        for (int j = 0; j < MAZE_WIDTH; j++) {
            maze[i][j] = 1;
        }
    }

    // Create the starting and ending points of the maze
    int startX = 0;
    int startY = 0;
    int endX = MAZE_WIDTH - 1;
    int endY = MAZE_HEIGHT - 1;

    // Generate the maze using a depth-first search algorithm
    int currentX = startX;
    int currentY = startY;
    int visitedCells = 1;
    bool visited[MAZE_HEIGHT][MAZE_WIDTH];
    visited[currentY][currentX] = true;

    while (visitedCells < MAZE_WIDTH * MAZE_HEIGHT) {
        // Check if there are any unvisited neighbors
        int neighbors[4][2] = {
            {currentX - 1, currentY}, // Left
            {currentX + 1, currentY}, // Right
            {currentX, currentY - 1}, // Up
            {currentX, currentY + 1}  // Down
        };
        int numNeighbors = 0;
        for (int i = 0; i < 4; i++) {
            int neighborX = neighbors[i][0];
            int neighborY = neighbors[i][1];
            if (neighborX >= 0 && neighborX < MAZE_WIDTH && neighborY >= 0 && neighborY < MAZE_HEIGHT && !visited[neighborY][neighborX]) {
                numNeighbors++;
            }
        }

        // If there are no unvisited neighbors, backtrack
        if (numNeighbors == 0) {
            do {
                currentX--;
                if (currentX < 0) {
                    currentX = MAZE_WIDTH - 1;
                    currentY--;
                }
            } while (visited[currentY][currentX]);
        } else {
            // Choose a random unvisited neighbor
            int neighborIndex = rand() % numNeighbors;
            for (int i = 0; i < 4; i++) {
                int neighborX = neighbors[i][0];
                int neighborY = neighbors[i][1];
                if (neighborX >= 0 && neighborX < MAZE_WIDTH && neighborY >= 0 && neighborY < MAZE_HEIGHT && !visited[neighborY][neighborX]) {
                    if (neighborIndex == 0) {
                        maze[currentY][currentX] &= ~2; // Clear the left wall
                        maze[neighborY][neighborX] &= ~8; // Clear the right wall
                        currentX = neighborX;
                        currentY = neighborY;
                        visited[currentY][currentX] = true;
                        visitedCells++;
                        break;
                    }
                    neighborIndex--;
                }
            }
        }
    }

    // Print the maze to the console
    for (int i = 0; i < MAZE_HEIGHT; i++) {
        for (int j = 0; j < MAZE_WIDTH; j++) {
            if (maze[i][j] & 1) {
                printf("#"); // Wall
            } else if (maze[i][j] & 2) {
                printf("|"); // Left wall
            } else if (maze[i][j] & 4) {
                printf("-"); // Top wall
            } else if (maze[i][j] & 8) {
                printf("|"); // Right wall
            } else {
                printf(" "); // Open space
            }
        }
        printf("\n");
    }

    return 0;
}