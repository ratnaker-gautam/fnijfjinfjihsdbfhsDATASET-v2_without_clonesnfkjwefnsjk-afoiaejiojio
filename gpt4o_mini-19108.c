//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

#define WALL 1
#define PATH 0

int maze[HEIGHT][WIDTH];

// Function to initialize the maze with walls
void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze[y][x] = WALL;
        }
    }
}

// Print the maze to the console
void printMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (maze[y][x] == WALL) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Function to check if a position is valid for path creation
int isValid(int x, int y) {
    return (x > 0 && x < WIDTH - 1 && y > 0 && y < HEIGHT - 1 && maze[y][x] == WALL);
}

// Recursive function to generate the maze using DFS 
void generateMaze(int x, int y) {
    int directions[4][2] = { {2, 0}, {0, 2}, {-2, 0}, {0, -2} };
    
    // Shuffle directions
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int tempX = directions[i][0];
        int tempY = directions[i][1];
        directions[i][0] = directions[j][0];
        directions[i][1] = directions[j][1];
        directions[j][0] = tempX;
        directions[j][1] = tempY;
    }
    
    for (int i = 0; i < 4; i++) {
        int newX = x + directions[i][0];
        int newY = y + directions[i][1];
        if (isValid(newX, newY)) {
            maze[newY][newX] = PATH; // Create a path at the new position
            maze[y + directions[i][1] / 2][x + directions[i][0] / 2] = PATH; // Remove wall between
            generateMaze(newX, newY); // Recursively generate Maze
        }
    }
}

int main() {
    srand(time(0)); // Seed for random number generation
    initializeMaze(); // Initialize the maze
    maze[1][1] = PATH; // Start point
    generateMaze(1, 1); // Generate the maze starting from (1,1)
    printMaze(); // Print the generated maze
    return 0;
}