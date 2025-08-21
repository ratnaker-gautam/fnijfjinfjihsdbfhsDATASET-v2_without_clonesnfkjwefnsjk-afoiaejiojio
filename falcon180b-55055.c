//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: careful
#include <stdio.h>
#include <stdlib.h>

#define SIZE 25

void generateMaze(char maze[SIZE][SIZE]);
void printMaze(char maze[SIZE][SIZE]);
int checkExit(int x, int y, char maze[SIZE][SIZE]);
void solveMaze(char maze[SIZE][SIZE]);

int main() {
    char maze[SIZE][SIZE];

    generateMaze(maze);
    printMaze(maze);
    solveMaze(maze);

    return 0;
}

void generateMaze(char maze[SIZE][SIZE]) {
    int x, y;

    for (x = 0; x < SIZE; x++) {
        for (y = 0; y < SIZE; y++) {
            maze[x][y] = rand() % 2? '.' : '#';
        }
    }

    // Set start and exit points
    maze[0][0] = '.';
    maze[SIZE - 1][SIZE - 1] = 'E';
}

void printMaze(char maze[SIZE][SIZE]) {
    int x, y;

    for (x = 0; x < SIZE; x++) {
        for (y = 0; y < SIZE; y++) {
            printf("%c", maze[x][y]);
        }
        printf("\n");
    }
}

int checkExit(int x, int y, char maze[SIZE][SIZE]) {
    if (x == SIZE - 1 && y == SIZE - 1) {
        return 1;
    }

    return 0;
}

void solveMaze(char maze[SIZE][SIZE]) {
    int x = 0, y = 0;
    int dx[] = { 0, 1, 0, -1 };
    int dy[] = { 1, 0, -1, 0 };

    while (!checkExit(x, y, maze)) {
        int r = rand() % 4;
        x += dx[r];
        y += dy[r];

        if (maze[x][y] == '#') {
            x -= dx[r];
            y -= dy[r];
        }
    }

    printf("Solution: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%c", maze[i][y]);
    }
    printf("\n");
}