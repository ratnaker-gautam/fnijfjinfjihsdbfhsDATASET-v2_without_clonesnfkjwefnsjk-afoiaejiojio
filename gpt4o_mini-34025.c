//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21 // Width of the maze including walls
#define HEIGHT 11 // Height of the maze including walls

// Directions for movement: up, down, left, right
const int dir[4][2] = {{-2, 0}, {2, 0}, {0, -2}, {0, 2}};

// Function prototypes
void initializeMaze(char maze[HEIGHT][WIDTH]);
void generateMaze(char maze[HEIGHT][WIDTH], int x, int y);
void printMaze(char maze[HEIGHT][WIDTH]);

int main() {
    char maze[HEIGHT][WIDTH];

    // Initialize the random number generator
    srand(time(NULL));
    
    // Initialize and generate the maze
    initializeMaze(maze);
    generateMaze(maze, 1, 1); // Start generating from (1, 1)
    
    // Print the generated maze
    printMaze(maze);

    return 0;
}

// Initialize the maze with walls and pathways
void initializeMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i % 2 == 0 || j % 2 == 0) {
                maze[i][j] = '#'; // Walls
            } else {
                maze[i][j] = ' '; // Pathways
            }
        }
    }
}

// Function to generate the maze using depth-first search
void generateMaze(char maze[HEIGHT][WIDTH], int x, int y) {
    int directions[4] = {0, 1, 2, 3};
    // Shuffle directions to ensure random results
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        // Swap directions
        int temp = directions[i];
        directions[i] = directions[j];
        directions[j] = temp;
    }

    for (int i = 0; i < 4; i++) {
        int nx = x + dir[directions[i]][0];
        int ny = y + dir[directions[i]][1];
        
        // Check if the new position is within bounds
        if (nx > 0 && nx < HEIGHT && ny > 0 && ny < WIDTH && maze[nx][ny] == ' ') {
            // Knock down the wall between the current position and the new position
            maze[x + dir[directions[i]][0] / 2][y + dir[directions[i]][1] / 2] = ' ';
            // Recursively generate the maze from the new position
            generateMaze(maze, nx, ny);
        }
    }
}

// Function to print the maze to the console
void printMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(maze[i][j]);
        }
        putchar('\n');
    }
}