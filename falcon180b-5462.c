//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROW 10
#define COL 10

// Function to generate random maze
void generateMaze(char maze[ROW][COL]) {
    int startRow = rand() % ROW;
    int startCol = rand() % COL;

    maze[startRow][startCol] = 'S'; // Starting point

    int count = 0;
    int row, col;

    while (count < ROW * COL / 2) {
        row = rand() % ROW;
        col = rand() % COL;

        if (maze[row][col] == '#') {
            count++;
            maze[row][col] = '.';
        }
    }
}

// Function to print maze
void printMaze(char maze[ROW][COL]) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

// Function to find route
void findRoute(char maze[ROW][COL]) {
    int startRow = 0;
    int startCol = 0;

    while (maze[startRow][startCol]!= 'S') {
        startRow = rand() % ROW;
        startCol = rand() % COL;
    }

    int endRow = 0;
    int endCol = 0;

    while (maze[endRow][endCol]!= 'E') {
        endRow = rand() % ROW;
        endCol = rand() % COL;
    }

    printf("Start: (%d, %d)\n", startRow, startCol);
    printf("End:   (%d, %d)\n", endRow, endCol);
}

int main() {
    srand(time(NULL));

    char maze[ROW][COL];
    generateMaze(maze);

    printMaze(maze);

    findRoute(maze);

    return 0;
}