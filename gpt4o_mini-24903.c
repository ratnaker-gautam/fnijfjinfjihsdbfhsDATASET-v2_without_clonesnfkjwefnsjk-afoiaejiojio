//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

typedef struct {
    int x, y;
} Position;

// Directions - right, down, left, up
int dirX[4] = {1, 0, -1, 0};
int dirY[4] = {0, 1, 0, -1};

// Maze representation
int maze[HEIGHT][WIDTH];

// Function prototypes
void initializeMaze();
void printMaze();
void generateMaze(int x, int y);
int isInBounds(int x, int y);
int canCarve(int x, int y);

int main() {
    srand(time(NULL)); // Seed random number generator

    initializeMaze();
    generateMaze(1, 1); // Start generation from (1, 1)
    printMaze();

    return 0;
}

void initializeMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = 1; // Fill maze with walls (1)
        }
    }

    // Create an initial path to start the maze
    for (int i = 1; i < HEIGHT; i += 2) {
        for (int j = 1; j < WIDTH; j += 2) {
            maze[i][j] = 0; // Create paths (0)
        }
    }
}

void printMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j] == 1) 
                printf("██"); // Wall
            else 
                printf("  "); // Path
        }
        printf("\n");
    }
}

void generateMaze(int x, int y) {
    int directions[] = {0, 1, 2, 3};
    
    // Shuffle directions
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int temp = directions[i];
        directions[i] = directions[j];
        directions[j] = temp;
    }

    for (int i = 0; i < 4; i++) {
        int dir = directions[i];
        int newX = x + dirX[dir] * 2;
        int newY = y + dirY[dir] * 2;

        if (isInBounds(newX, newY) && canCarve(newX, newY)) {
            maze[x + dirX[dir]][y + dirY[dir]] = 0; // Carve the path
            maze[newX][newY] = 0; // Create new path
            generateMaze(newX, newY); // Recursively generate maze
        }
    }
}

int isInBounds(int x, int y) {
    return (x > 0 && x < WIDTH && y > 0 && y < HEIGHT);
}

int canCarve(int x, int y) {
    int count = 0;

    // Count how many neighboring cells are paths
    for (int i = 0; i < 4; i++) {
        int nx = x + dirX[i];
        int ny = y + dirY[i];
        if (isInBounds(nx, ny) && maze[ny][nx] == 0) {
            count++;
        }
    }

    return count < 2; // Can carve if there are fewer than 2 path neighbors
}