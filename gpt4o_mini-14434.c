//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: retro
#include <stdio.h>
#include <stdlib.h>

#define ROW 7
#define COL 7

void printMaze(int maze[ROW][COL]);
int solveMaze(int maze[ROW][COL], int x, int y, int solution[ROW][COL]);
int isSafe(int maze[ROW][COL], int x, int y);

int main() {
    int maze[ROW][COL] = {
        { 1, 0, 0, 0, 0, 0, 0 },
        { 1, 1, 0, 1, 1, 1, 1 },
        { 0, 1, 0, 0, 0, 0, 0 },
        { 0, 1, 1, 1, 1, 1, 0 },
        { 0, 0, 0, 0, 0, 1, 0 },
        { 0, 1, 1, 1, 0, 1, 0 },
        { 0, 0, 0, 0, 0, 0, 1 }
    };

    int solution[ROW][COL] = { { 0 } };

    printf("Maze:\n");
    printMaze(maze);

    if (solveMaze(maze, 0, 0, solution) == 0) {
        printf("No solution found!\n");
    } else {
        printf("Solution path:\n");
        printMaze(solution);
    }
    return 0;
}

void printMaze(int maze[ROW][COL]) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            if (maze[i][j] == 1)
                printf(" # "); // represents open path
            else
                printf(" . "); // represents wall
        }
        printf("\n");
    }
    printf("\n");
}

int solveMaze(int maze[ROW][COL], int x, int y, int solution[ROW][COL]) {
    // If (x,y) is the destination return true
    if (x == ROW - 1 && y == COL - 1) {
        solution[x][y] = 1;
        return 1;
    }

    // Check if maze[x][y] is valid
    if (isSafe(maze, x, y) == 1) {
        // Mark x,y as part of the solution path
        solution[x][y] = 1;

        // Move forward in x direction
        if (solveMaze(maze, x + 1, y, solution) == 1)
            return 1;

        // If moving in x direction doesn't give a solution then
        // move down in y direction
        if (solveMaze(maze, x, y + 1, solution) == 1)
            return 1;

        // If none of the above movements work then BACKTRACK:
        solution[x][y] = 0;
        return 0;
    }
    return 0;
}

int isSafe(int maze[ROW][COL], int x, int y) {
    return (x >= 0 && x < ROW && y >= 0 && y < COL && maze[x][y] == 1);
}