//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

// Directions
#define UP 0
#define RIGHT 1
#define DOWN 2
#define LEFT 3

// Maze representation
char maze[HEIGHT][WIDTH];

// Function prototypes
void initializeMaze();
void printMaze();
void generateMaze(int, int);
void carvePassages(int, int);

// Main function
int main() {
    srand(time(NULL));  // Seed for random number generation

    initializeMaze();   // Initialize the maze
    generateMaze(1, 1); // Start generating maze from (1, 1)

    printMaze();        // Print the generated maze

    return 0;
}

// Initialize the maze with walls
void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x % 2 == 0 || y % 2 == 0) {
                maze[y][x] = '#'; // Wall
            } else {
                maze[y][x] = ' '; // Empty space
            }
        }
    }
}

// Print the maze to the console
void printMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(maze[y][x]);
        }
        putchar('\n');
    }
}

// Generate the maze using recursive backtracking
void generateMaze(int x, int y) {
    carvePassages(x, y);
}

// Carve passages in the maze
void carvePassages(int x, int y) {
    int directions[4] = {UP, RIGHT, DOWN, LEFT};
    
    // Shuffle the directions
    for (int i = 0; i < 4; i++) {
        int r = rand() % 4;
        int temp = directions[i];
        directions[i] = directions[r];
        directions[r] = temp;
    }

    for (int i = 0; i < 4; i++) {
        int dir = directions[i];

        int nx = x, ny = y;

        // Move in the chosen direction
        switch (dir) {
            case UP: 
                ny -= 2; 
                break;
            case RIGHT: 
                nx += 2; 
                break;
            case DOWN: 
                ny += 2; 
                break;
            case LEFT: 
                nx -= 2; 
                break;
        }

        // Check if the new position is inside the maze and is a wall
        if (nx > 0 && nx < WIDTH - 1 && ny > 0 && ny < HEIGHT - 1 && maze[ny][nx] == ' ') {
            // Carve a passage
            maze[ny][nx] = ' ';
            maze[y + (ny - y) / 2][x + (nx - x) / 2] = ' ';
            carvePassages(nx, ny);
        }
    }
}