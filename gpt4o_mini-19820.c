//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

#define WALL 'X'
#define PATH ' '

char maze[HEIGHT][WIDTH];

// Function to initialize the maze with walls
void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze[y][x] = WALL;
        }
    }
}

// Function to print the maze
void printMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", maze[y][x]);
        }
        printf("\n");
    }
}

// Function to check if a cell can be visited
int canVisit(int x, int y) {
    return (x > 1 && x < WIDTH - 2 &&
            y > 1 && y < HEIGHT - 2 &&
            maze[y][x] == WALL);
}

// Recursive function to generate the maze using backtracking
void generateMaze(int x, int y) {
    int directions[4] = {0, 1, 2, 3};
    for (int i = 0; i < 4; i++) {
        int temp = directions[i];
        int randIndex = rand() % (4 - i) + i;
        directions[i] = directions[randIndex];
        directions[randIndex] = temp;
    }

    for (int i = 0; i < 4; i++) {
        int dir = directions[i];

        int nx = x, ny = y;

        switch (dir) {
            case 0: ny -= 2; break; // Up
            case 1: ny += 2; break; // Down
            case 2: nx -= 2; break; // Left
            case 3: nx += 2; break; // Right
        }

        if (canVisit(nx, ny)) {
            maze[ny][nx] = PATH; // Mark path

            // Remove the wall between current and next
            maze[y + (ny - y) / 2][x + (nx - x) / 2] = PATH;

            generateMaze(nx, ny); // Recursive call
        }
    }
}

int main() {
    srand(time(NULL));

    initializeMaze();

    // Start generating the maze from a random position
    int startX = 1 + (rand() % ((WIDTH - 1) / 2)) * 2;
    int startY = 1 + (rand() % ((HEIGHT - 1) / 2)) * 2;
    
    maze[startY][startX] = PATH; // Set starting point
    generateMaze(startX, startY);

    // Set the entrance and exit
    maze[1][0] = PATH; // Entrance
    maze[HEIGHT - 2][WIDTH - 1] = PATH; // Exit

    printMaze();
    
    return 0;
}