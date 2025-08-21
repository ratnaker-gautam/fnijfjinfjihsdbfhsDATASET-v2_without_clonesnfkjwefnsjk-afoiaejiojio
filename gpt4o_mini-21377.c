//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

#define WALL '#'
#define PATH ' '

char maze[HEIGHT][WIDTH];

// Function to initialize the maze with walls
void initializeMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = WALL;
        }
    }
}

// Print the maze to the console
void printMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

// Function to carve a path in the maze using recursive backtracking
void carvePath(int x, int y) {
    // Directions arrays for moving in the maze: up, down, left, right
    int directions[4][2] = { {0, 2}, {2, 0}, {0, -2}, {-2, 0} };
    // Shuffle directions
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int temp_x = directions[i][0];
        int temp_y = directions[i][1];
        directions[i][0] = directions[j][0];
        directions[i][1] = directions[j][1];
        directions[j][0] = temp_x;
        directions[j][1] = temp_y;
    }

    for (int i = 0; i < 4; i++) {
        int new_x = x + directions[i][0];
        int new_y = y + directions[i][1];
        
        // Check if the new coordinates are within bounds
        if (new_x >= 0 && new_x < WIDTH && new_y >= 0 && new_y < HEIGHT && maze[new_y][new_x] == WALL) {
            // Carve a path by changing the walls into paths
            maze[new_y][new_x] = PATH;
            maze[y + (new_y - y) / 2][x + (new_x - x) / 2] = PATH;
            carvePath(new_x, new_y);
        }
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    initializeMaze();

    // Start carving the maze from a random position
    int startX = (rand() % (WIDTH / 2)) * 2; // Ensure even starting position
    int startY = (rand() % (HEIGHT / 2)) * 2; // Ensure even starting position
    maze[startY][startX] = PATH; // Mark starting position as a path
    carvePath(startX, startY); // Start carving the maze

    // Print the generated maze
    printf("Generated Maze:\n");
    printMaze();

    return 0;
}