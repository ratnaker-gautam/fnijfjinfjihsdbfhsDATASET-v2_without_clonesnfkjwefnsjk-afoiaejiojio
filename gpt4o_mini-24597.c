//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define WIDTH 21
#define HEIGHT 21

// Directions for moving in the maze
int dirX[4] = {1, -1, 0, 0};
int dirY[4] = {0, 0, 1, -1};

// Maze representation
char maze[HEIGHT][WIDTH];

// Function to initialize the maze with walls
void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x % 2 == 0 || y % 2 == 0) {
                maze[y][x] = '#'; // Wall
            } else {
                maze[y][x] = ' '; // Path
            }
        }
    }
}

// Function to check if the position is valid
bool isValid(int x, int y) {
    return (x > 0 && x < WIDTH && y > 0 && y < HEIGHT && maze[y][x] == ' ');
}

// Depth-First Search for maze generation
void generateMaze(int x, int y) {
    int directions[4] = {0, 1, 2, 3};
  
    // Shuffle directions
    for (int i = 0; i < 4; i++) {
        int randIndex = rand() % 4;
        int temp = directions[i];
        directions[i] = directions[randIndex];
        directions[randIndex] = temp;
    }

    for (int i = 0; i < 4; i++) {
        int nx = x + dirX[directions[i]] * 2;
        int ny = y + dirY[directions[i]] * 2;

        if (isValid(nx, ny)) {
            maze[y + dirY[directions[i]]][x + dirX[directions[i]]] = ' '; // Removing wall
            maze[ny][nx] = ' '; // Marking path
            generateMaze(nx, ny);
        }
    }
}

// Function to print the maze
void printMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", maze[y][x]);
        }
        printf("\n");
    }
}

// Main function
int main() {
    srand(time(0)); // Seed for random number generation
    initializeMaze();
    maze[1][1] = ' '; // Starting point
    generateMaze(1, 1);
    printMaze();
    
    return 0;
}