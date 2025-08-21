//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

// Directions for movement: up, down, left, right
const int dirX[4] = {0, 0, -1, 1};
const int dirY[4] = {-1, 1, 0, 0};

// Maze grid
char maze[HEIGHT][WIDTH];
int visited[HEIGHT][WIDTH];

// Function to initialize the maze
void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x % 2 == 0 || y % 2 == 0) {
                maze[y][x] = '#'; // Wall
            } else {
                maze[y][x] = ' '; // Path
            }
            visited[y][x] = 0; // Not visited
        }
    }
}

// Function to check if the next cell is valid
int isValid(int x, int y) {
    return (x > 0 && x < WIDTH && y > 0 && y < HEIGHT);
}

// Recursive function to generate the maze
void generateMaze(int x, int y) {
    visited[y][x] = 1; // Mark the current cell as visited

    // Randomly order the directions
    int dirOrder[4] = {0, 1, 2, 3};
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int temp = dirOrder[i];
        dirOrder[i] = dirOrder[j];
        dirOrder[j] = temp;
    }

    for (int i = 0; i < 4; i++) {
        int dx = dirX[dirOrder[i]];
        int dy = dirY[dirOrder[i]];

        int newX = x + dx * 2;
        int newY = y + dy * 2;

        if (isValid(newX, newY) && !visited[newY][newX]) {
            maze[y + dy][x + dx] = ' '; // Remove wall
            generateMaze(newX, newY); // Recursive call
        }
    }
}

// Function to print the maze
void printMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(maze[y][x]);
        }
        putchar('\n');
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    initializeMaze(); // Initialize the maze
    generateMaze(1, 1); // Start generation from (1, 1)

    printf("Generated Maze:\n");
    printMaze(); // Print the generated maze

    return 0;
}