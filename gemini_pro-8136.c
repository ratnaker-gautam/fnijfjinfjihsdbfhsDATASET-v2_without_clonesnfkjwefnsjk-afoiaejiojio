//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define WIDTH 50
#define HEIGHT 25

// Maze representation
int maze[HEIGHT][WIDTH];

// Function to generate a random number between two values
int randRange(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to initialize the maze
void initMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = 1; // 1 represents a wall
        }
    }
}

// Function to generate the maze using depth-first search
void generateMaze(int x, int y) {
    // Mark the current cell as visited
    maze[y][x] = 0;

    // Randomly select a neighbor cell
    int neighbors[4][2] = {
        {x - 1, y}, // Left
        {x + 1, y}, // Right
        {x, y - 1}, // Up
        {x, y + 1}  // Down
    };
    int randIndex = randRange(0, 3);
    int nextX = neighbors[randIndex][0];
    int nextY = neighbors[randIndex][1];

    // Recursively generate the maze from the neighbor cell
    while (maze[nextY][nextX] == 1) {
        generateMaze(nextX, nextY);
    }
}

// Function to print the maze
void printMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j] == 0 ? ' ' : '#');
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    initMaze();
    generateMaze(randRange(1, WIDTH - 2), randRange(1, HEIGHT - 2));
    printMaze();
    return 0;
}