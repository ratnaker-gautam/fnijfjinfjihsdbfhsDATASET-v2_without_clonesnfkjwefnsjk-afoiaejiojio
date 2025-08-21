//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50
#define MAX_ROWS 1000
#define MAX_COLS 1000

// Define maze
int maze[MAX_ROWS][MAX_COLS];
int row = 0;
int col = 0;
int direction[4] = {0, 1, 0, -1};

// Create a maze
void createMaze() {
    int r, c;
    srand(time(0));

    // Generate random maze
    for (r = 0; r < MAX_ROWS; r++) {
        for (c = 0; c < MAX_COLS; c++) {
            maze[r][c] = 0;
        }
    }

    while (row < MAX_ROWS - 1 && col < MAX_COLS - 1) {
        int i = rand() % 4;
        r = row + direction[i];
        c = col + direction[i + 1];

        if (r >= 0 && r < MAX_ROWS && c >= 0 && c < MAX_COLS && maze[r][c] == 0) {
            maze[r][c] = 1;
            row = r;
            col = c;
        }
    }
}

// Print maze
void printMaze() {
    int r, c;
    for (r = 0; r < MAX_ROWS; r++) {
        for (c = 0; c < MAX_COLS; c++) {
            if (maze[r][c] == 1) {
                printf("X");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    createMaze();
    printMaze();
    return 0;
}