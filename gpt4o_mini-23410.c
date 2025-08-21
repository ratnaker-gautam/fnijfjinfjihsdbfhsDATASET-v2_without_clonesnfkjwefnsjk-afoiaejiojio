//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

// Directions for moving in the maze (up, down, left, right)
int dirX[4] = {0, 0, -1, 1};
int dirY[4] = {-1, 1, 0, 0};

// Structure to hold the maze grid
typedef struct {
    int cells[HEIGHT][WIDTH];
} Maze;

// Function prototypes
void initializeMaze(Maze *maze);
void generateMaze(Maze *maze, int x, int y);
void printMaze(const Maze *maze);
bool isInBounds(int x, int y);
bool hasNeighbors(int x, int y, Maze *maze);

int main() {
    srand(time(NULL)); // Seed the random number generator
    
    Maze maze;
    initializeMaze(&maze);
    
    generateMaze(&maze, 1, 1); // Start generating the maze from (1, 1)
    
    printMaze(&maze);
    return 0;
}

void initializeMaze(Maze *maze) {
    // Initialize the maze with walls and a starting point
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            maze->cells[y][x] = 1; // 1 represents a wall
        }
    }
    
    // Create a path at the starting point
    maze->cells[1][1] = 0; // 0 represents a path
}

void generateMaze(Maze *maze, int x, int y) {
    // Create a random order of directions to explore
    int directions[4] = {0, 1, 2, 3};
    for (int i = 0; i < 4; ++i) {
        int j = rand() % 4; // Shuffle directions
        int temp = directions[i];
        directions[i] = directions[j];
        directions[j] = temp;
    }
    
    // Try to carve paths in random directions
    for (int i = 0; i < 4; ++i) {
        int dx = dirX[directions[i]];
        int dy = dirY[directions[i]];
        
        int nx = x + dx * 2; // Move two steps in the current direction
        int ny = y + dy * 2;
        
        if (isInBounds(nx, ny) && maze->cells[ny][nx] == 1) {
            maze->cells[y + dy][x + dx] = 0; // Carve the path
            maze->cells[ny][nx] = 0; // Mark the end of the path
            
            // Recursively generate paths from the new cell
            generateMaze(maze, nx, ny);
        }
    }
}

bool isInBounds(int x, int y) {
    return (x > 0 && x < WIDTH && y > 0 && y < HEIGHT);
}

void printMaze(const Maze *maze) {
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            if (maze->cells[y][x] == 1) {
                printf("#"); // Print wall
            } else {
                printf(" "); // Print path
            }
        }
        printf("\n");
    }
}