//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define WALL '#'
#define PATH ' '
#define START 'S'
#define END 'E'

char maze[HEIGHT][WIDTH];

// Directions for maze generation
int deltaRow[] = {0, 0, -1, 1};
int deltaCol[] = {-1, 1, 0, 0};

void initializeMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = WALL;
        }
    }
}

void printMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int isValid(int row, int col) {
    return row >= 0 && row < HEIGHT && col >= 0 && col < WIDTH && maze[row][col] == WALL;
}

void carvePath(int row, int col) {
    maze[row][col] = PATH;

    // Shuffle directions
    for (int i = 0; i < 4; i++) {
        int randIndex = rand() % 4;
        int tempRow = deltaRow[i];
        int tempCol = deltaCol[i];
        deltaRow[i] = deltaRow[randIndex];
        deltaCol[i] = deltaCol[randIndex];
        deltaRow[randIndex] = tempRow;
        deltaCol[randIndex] = tempCol;
    }

    for (int i = 0; i < 4; i++) {
        int newRow = row + deltaRow[i] * 2;
        int newCol = col + deltaCol[i] * 2;

        if (isValid(newRow, newCol)) {
            maze[row + deltaRow[i]][col + deltaCol[i]] = PATH;
            carvePath(newRow, newCol);
        }
    }
}

void generateMaze() {
    srand(time(NULL));
    initializeMaze();
    carvePath(1, 1);
    maze[1][1] = START; // Set starting point
    maze[HEIGHT - 2][WIDTH - 2] = END; // Set ending point
}

int main() {
    generateMaze();
    printMaze();
    return 0;
}