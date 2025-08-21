//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21
#define WALL_CHAR '#'
#define SPACE_CHAR ' '

void initializeMaze(char maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x % 2 == 0 || y % 2 == 0) {
                maze[y][x] = WALL_CHAR; // Place walls
            } else {
                maze[y][x] = SPACE_CHAR; // Place spaces
            }
        }
    }
}

void carvePath(char maze[HEIGHT][WIDTH], int y, int x) {
    int directions[4][2] = {
        { -2, 0 }, // Up
        { 2, 0 },  // Down
        { 0, -2 }, // Left
        { 0, 2 }   // Right
    };

    // Shuffle directions
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int tmpY = directions[i][0], tmpX = directions[i][1];
        directions[i][0] = directions[j][0];
        directions[i][1] = directions[j][1];
        directions[j][0] = tmpY;
        directions[j][1] = tmpX;
    }

    for (int i = 0; i < 4; i++) {
        int newY = y + directions[i][0];
        int newX = x + directions[i][1];

        if (newY > 0 && newY < HEIGHT && newX > 0 && newX < WIDTH && 
            maze[newY][newX] == SPACE_CHAR) {
            // Carve wall between current and next cell
            maze[y + directions[i][0] / 2][x + directions[i][1] / 2] = SPACE_CHAR;
            carvePath(maze, newY, newX);
        }
    }
}

void printMaze(char maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(maze[y][x]);
        }
        putchar('\n');
    }
}

int main() {
    char maze[HEIGHT][WIDTH];
    
    srand(time(NULL));  // Seed the random number generator
    initializeMaze(maze);
    carvePath(maze, 1, 1); // Start carving from (1, 1)

    printf("Here’s your procedurally generated maze!\n");
    printMaze(maze);

    return 0;
}