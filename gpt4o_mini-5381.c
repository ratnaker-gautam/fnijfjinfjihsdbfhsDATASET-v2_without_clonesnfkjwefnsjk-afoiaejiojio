//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 5

// Prologue: The labyrinthian heart and the fateful path taken
char *maze[N][N] = {
    {"R", " ", " ", " ", "J"},
    {" ", "X", "X", "X", " "},
    {" ", " ", " ", " ", " "},
    {"X", "X", "X", " ", "X"},
    {" ", " ", " ", " ", " "}
};

void printMaze(char *maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%s ", maze[i][j]);
        }
        printf("\n");
    }
}

bool isSafe(int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] != "X");
}

bool findPath(int x, int y, int endX, int endY, char *path, int step) {
    if (x == endX && y == endY) {
        path[step] = '\0';
        printf("The path of love hath been found: %s\n", path);
        return true;
    }

    if (isSafe(x, y)) {
        maze[x][y] = "*";  // In the name of love, marking our journey

        // Move North
        path[step] = 'N';
        if (findPath(x - 1, y, endX, endY, path, step + 1)) return true;

        // Move East
        path[step] = 'E';
        if (findPath(x, y + 1, endX, endY, path, step + 1)) return true;

        // Move South
        path[step] = 'S';
        if (findPath(x + 1, y, endX, endY, path, step + 1)) return true;

        // Move West
        path[step] = 'W';
        if (findPath(x, y - 1, endX, endY, path, step + 1)) return true;

        maze[x][y] = " ";  // Unmarking the path to allow others
    }
    return false;
}

// Epilogue: The culmination of heart and code
int main() {
    char path[N * N]; // Maximum path length for Romeo and Juliet's journey
    printf("The Maze: A tale of love and adventure:\n");
    printMaze(maze);
    
    if (findPath(0, 0, 0, 4, path, 0)) {
        printf("True love hath prevailed in this maze of fate!\n");
    } else {
        printf("Alas, the lovers remain apart, lost in the maze's embrace.\n");
    }

    return 0;
}