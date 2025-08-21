//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

char maze[HEIGHT][WIDTH];
int visited[HEIGHT][WIDTH];

// Directions for moving in the maze
int dx[4] = { 1, 0, -1, 0 };
int dy[4] = { 0, 1, 0, -1 };

// Function to initialize the maze with walls
void initializeMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = '#'; // Fill maze with walls
            visited[i][j] = 0; // Set visited to false
        }
    }
}

// Function to print the maze
void printMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a cell can be visited
int isValid(int x, int y) {
    return (x > 0 && x < HEIGHT - 1 && y > 0 && y < WIDTH - 1 && maze[x][y] == '#');
}

// Function to carve out a maze using recursive backtracking
void carveMaze(int x, int y) {
    visited[x][y] = 1;
    maze[x][y] = ' '; // Carve the path in the maze

    // Randomize the directions
    for (int i = 0; i < 4; i++) {
        int direction = rand() % 4;
        int nx = x + dx[direction] * 2;
        int ny = y + dy[direction] * 2;

        // Check if the new cell is valid to visit
        if (isValid(nx, ny) && !visited[nx][ny]) {
            maze[x + dx[direction]][y + dy[direction]] = ' '; // Carve between cells
            carveMaze(nx, ny); // Recur to next cell
        }
    }
}

// Function to generate the maze
void generateMaze() {
    // Start point should be an even position
    int startX = (rand() % ((HEIGHT / 2) - 1)) * 2 + 1;
    int startY = (rand() % ((WIDTH / 2) - 1)) * 2 + 1;

    carveMaze(startX, startY);
}

// Entry point of the program
int main() {
    srand(time(0)); // Seed the random number generator
    initializeMaze(); // Initialize our maze

    printf("Generating your maze... Hold on tight!\n");
    generateMaze(); // Generate the maze
    printf("Maze generated! Here it is:\n");
    printMaze(); // Print the generated maze

    return 0;
}