//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

// Directions for moving in the maze (N, S, E, W)
int direction[4][2] = {
    {-1, 0}, // North
    {1, 0},  // South
    {0, 1},  // East
    {0, -1}  // West
};

// Maze grid
char maze[HEIGHT][WIDTH];

// To check if the current position is valid
int isValid(int x, int y) {
    return (x > 0 && x < HEIGHT - 1 && y > 0 && y < WIDTH - 1);
}

// Shuffle directions for random movement
void shuffleDirections() {
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int tempX = direction[i][0];
        int tempY = direction[i][1];
        direction[i][0] = direction[j][0];
        direction[i][1] = direction[j][1];
        direction[j][0] = tempX;
        direction[j][1] = tempY;
    }
}

// Recursive function to create the maze
void generateMaze(int x, int y) {
    shuffleDirections();

    for (int i = 0; i < 4; i++) {
        int newX = x + direction[i][0] * 2;
        int newY = y + direction[i][1] * 2;

        if (isValid(newX, newY) && maze[newX][newY] == ' ') {
            maze[newX - direction[i][0]][newY - direction[i][1]] = ' ';
            maze[newX][newY] = ' ';
            generateMaze(newX, newY);
        }
    }
}

// Function to print the maze
void printMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(maze[i][j]);
        }
        putchar('\n');
    }
}

// Function to initialize the maze
void initializeMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i % 2 == 1 && j % 2 == 1) {
                maze[i][j] = ' '; // Path
            } else {
                maze[i][j] = '#'; // Wall
            }
        }
    }
}

int main() {
    srand(time(NULL)); // Random seed

    initializeMaze();
    maze[1][1] = ' '; // Start point
    generateMaze(1, 1);
    maze[HEIGHT - 2][WIDTH - 2] = ' '; // End point
    
    printf("Here's a procedurally generated maze for you:\n\n");
    printMaze();
    
    return 0;
}