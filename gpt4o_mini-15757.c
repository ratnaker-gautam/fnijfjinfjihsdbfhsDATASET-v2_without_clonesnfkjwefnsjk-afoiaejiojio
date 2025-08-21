//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define WALL '█'
#define SPACE ' '

typedef struct {
    int x;
    int y;
} Position;

void initializeMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = WALL; // Fill maze with walls initially
        }
    }
}

void printMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int isSafe(int x, int y, char maze[HEIGHT][WIDTH]) {
    return (x > 0 && y > 0 && x < HEIGHT - 1 && y < WIDTH - 1 && maze[x][y] == WALL);
}

void carvePath(char maze[HEIGHT][WIDTH], int x, int y) {
    maze[x][y] = SPACE; // Carve the path

    // Define directions: right, left, up, down
    int directions[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
    for (int i = 0; i < 4; i++) {
        int randIndex = rand() % 4;
        // Swap the current direction with a random direction
        int tempX = directions[i][0];
        int tempY = directions[i][1];
        directions[i][0] = directions[randIndex][0];
        directions[i][1] = directions[randIndex][1];
        directions[randIndex][0] = tempX;
        directions[randIndex][1] = tempY;
    }

    for (int i = 0; i < 4; i++) {
        int newX = x + directions[i][0] * 2;
        int newY = y + directions[i][1] * 2;
        if (isSafe(newX, newY, maze)) {
            maze[x + directions[i][0]][y + directions[i][1]] = SPACE; // Carve out the wall
            carvePath(maze, newX, newY); // Recur to carve further
        }
    }
}

void generateMaze(char maze[HEIGHT][WIDTH]) {
    srand(time(0)); // Seed the random number generator
    initializeMaze(maze);
    
    // Starting point
    int startX = 1; 
    int startY = 1;
    
    carvePath(maze, startX, startY);
}

int main() {
    char maze[HEIGHT][WIDTH];
    
    generateMaze(maze);
    printMaze(maze);
    
    return 0;
}