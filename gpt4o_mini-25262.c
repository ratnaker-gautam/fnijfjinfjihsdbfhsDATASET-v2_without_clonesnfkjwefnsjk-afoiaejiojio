//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

#define WALL '#'
#define PATH ' '

typedef struct {
    int x, y;
} Position;

char maze[HEIGHT][WIDTH];

// Function prototypes
void initializeMaze();
void generateMaze(int x, int y);
void printMaze();
int isValidMove(int x, int y);
void placeWalls();

int main() {
    srand(time(NULL)); // Seed for randomness
    initializeMaze();
    placeWalls();
    generateMaze(1, 1); // Start generating maze from position (1,1)
    printMaze();

    return 0;
}

// Initialize the maze with walls
void initializeMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = WALL;
        }
    }
}

// Randomly generate paths in the maze
void generateMaze(int x, int y) {
    int directions[4][2] = {{2, 0}, {-2, 0}, {0, 2}, {0, -2}};
    
    // Shuffle directions
    for (int i = 0; i < 4; i++) {
        int r = rand() % 4;
        int temp[2] = {directions[i][0], directions[i][1]};
        directions[i][0] = directions[r][0];
        directions[i][1] = directions[r][1];
        directions[r][0] = temp[0];
        directions[r][1] = temp[1];
    }

    for (int i = 0; i < 4; i++) {
        int newX = x + directions[i][0];
        int newY = y + directions[i][1];

        if (isValidMove(newX, newY)) {
            maze[newY][newX] = PATH; // Create a path
            maze[y + (directions[i][1] / 2)][x + (directions[i][0] / 2)] = PATH; // Remove wall between

            generateMaze(newX, newY); // Recur to generate the next path
        }
    }
}

// Check if the move is valid
int isValidMove(int x, int y) {
    return (x > 0 && x < WIDTH - 1 && y > 0 && y < HEIGHT - 1 && maze[y][x] == WALL);
}

// Randomly place some walls in the maze for aesthetic value
void placeWalls() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j] == WALL && rand() % 10 < 3) { // 30% chance to remain wall
                maze[i][j] = WALL;
            } else {
                maze[i][j] = (i % 2 == 0 || j % 2 == 0) ? WALL : PATH; // Ensuring walls on the grid
            }
        }
    }
}

// Print the maze to the console
void printMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(maze[i][j]);
        }
        putchar('\n');
    }
}