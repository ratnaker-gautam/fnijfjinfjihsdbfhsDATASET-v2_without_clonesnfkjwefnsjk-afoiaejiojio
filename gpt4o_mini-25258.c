//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21 // Must be an odd number
#define HEIGHT 21 // Must be an odd number

typedef struct {
    int x, y;
} Point;

void initializeMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i % 2 == 0 || j % 2 == 0) {
                maze[i][j] = '#'; // Wall
            } else {
                maze[i][j] = ' '; // Passable space
            }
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

int isValidMove(char maze[HEIGHT][WIDTH], int x, int y) {
    return (x > 0 && x < HEIGHT - 1 && y > 0 && y < WIDTH - 1 && maze[x][y] == ' ');
}

void carvePath(char maze[HEIGHT][WIDTH], int x, int y) {
    int directions[4][2] = {
        {0, 2},   // Down
        {2, 0},   // Right
        {0, -2},  // Up
        {-2, 0}   // Left
    };

    // Shuffle directions
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4; 
        int temp[2] = {directions[i][0], directions[i][1]};
        directions[i][0] = directions[j][0];
        directions[i][1] = directions[j][1];
        directions[j][0] = temp[0];
        directions[j][1] = temp[1];
    }

    for (int i = 0; i < 4; i++) {
        int nx = x + directions[i][0];
        int ny = y + directions[i][1];

        if (isValidMove(maze, nx, ny)) {
            maze[nx][ny] = ' '; // Carve the path
            maze[x + directions[i][0] / 2][y + directions[i][1] / 2] = ' '; // Remove the wall
            
            carvePath(maze, nx, ny); // Recursive call
        }
    }
}

void generateMaze(char maze[HEIGHT][WIDTH]) {
    srand(time(0));
    initializeMaze(maze);
    carvePath(maze, 1, 1); // Start carving from the first cell
}

int main() {
    char maze[HEIGHT][WIDTH];
    generateMaze(maze);
    printMaze(maze);
    return 0;
}