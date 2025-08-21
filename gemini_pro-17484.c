//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: lively
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the dimensions of our labyrinth
#define HEIGHT 20
#define WIDTH 30

// Initialize our maze as a two-dimensional array of cells
bool maze[HEIGHT][WIDTH];

// Set the starting and ending points of our maze
int startX, startY, endX, endY;

// Fire up the random number generator
void initRandom() {
    srand(time(NULL));
}

// Generate a maze using the classic depth-first search algorithm
void generateMaze() {
    // Initialize the maze with walls everywhere
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze[y][x] = true;
        }
    }

    // Set the starting and ending points
    startX = rand() % WIDTH;
    startY = rand() % HEIGHT;
    endX = rand() % WIDTH;
    endY = rand() % HEIGHT;

    // Recursively carve our path through the maze
    dfs(startX, startY);
}

// Our trusty depth-first search algorithm
void dfs(int x, int y) {
    // Mark the current cell as visited
    maze[y][x] = false;

    // Explore the neighbors of the current cell
    int neighbors[4][2] = {{x, y - 1}, {x, y + 1}, {x - 1, y}, {x + 1, y}};
    for (int i = 0; i < 4; i++) {
        int nx = neighbors[i][0];
        int ny = neighbors[i][1];

        // Make sure we're within the bounds of the maze
        if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT) {
            // If the neighbor is a wall, visit it
            if (maze[ny][nx] == true) {
                dfs(nx, ny);
            }
        }
    }
}

// Display the maze in all its glory
void printMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            // Print a wall or a path based on the cell's value
            printf("%c", maze[y][x] ? '#' : ' ');
        }
        printf("\n");
    }
}

// Let's play!
int main() {
    // Set the stage for our adventure
    initRandom();
    generateMaze();

    // Reveal the labyrinth to the world
    printf("Behold, the enigmatic maze!\n");
    printMaze();

    return 0;
}