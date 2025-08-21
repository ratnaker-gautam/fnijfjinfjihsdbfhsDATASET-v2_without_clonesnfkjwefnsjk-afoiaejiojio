//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

#define WALL 1
#define PATH 0

int maze[HEIGHT][WIDTH];

// Directions array for moving in the maze (up, down, left, right)
int directions[4][2] = {
    {-2, 0}, // Move up
    {2, 0},  // Move down
    {0, -2}, // Move left
    {0, 2}   // Move right
};

// Function to initialize the maze with walls
void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze[y][x] = WALL;
        }
    }
}

// Function to check if a cell is within bounds and is a wall
int isValid(int x, int y) {
    return (x > 0 && x < WIDTH && y > 0 && y < HEIGHT && maze[y][x] == WALL);
}

// Function to shuffle the directions array
void shuffleDirections() {
    for (int i = 0; i < 4; i++) {
        int r = rand() % 4;
        int temp[2] = { directions[i][0], directions[i][1] };
        directions[i][0] = directions[r][0];
        directions[i][1] = directions[r][1];
        directions[r][0] = temp[0];
        directions[r][1] = temp[1];
    }
}

// Recursive function to generate the maze
void generateMaze(int x, int y) {
    maze[y][x] = PATH; // Mark the current cell as a path

    shuffleDirections(); // Randomize directions each time we call this

    for (int i = 0; i < 4; i++) {
        int newX = x + directions[i][1];
        int newY = y + directions[i][0];
        if (isValid(newX, newY)) {
            // Remove the wall between the current cell and the chosen cell
            maze[y + directions[i][0] / 2][x + directions[i][1] / 2] = PATH;
            // Recursively continue to the new cell
            generateMaze(newX, newY);
        }
    }
}

// Function to print the maze to the console
void printMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (maze[y][x] == WALL) {
                printf("█");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Main function
int main() {
    srand(time(NULL)); // Seed for random number generation
    initializeMaze();  // Fill the maze with walls

    // Start generating the maze from a random position
    int startX = 1 + (rand() % ((WIDTH / 2) - 1)) * 2; // Ensure the starting point is odd
    int startY = 1 + (rand() % ((HEIGHT / 2) - 1)) * 2; // Ensure the starting point is odd
    maze[startY][startX] = PATH; // Set the start position
    generateMaze(startX, startY); // Start maze generation

    printMaze(); // Print the generated maze

    return 0;
}