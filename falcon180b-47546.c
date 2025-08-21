//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: systematic
#include <stdio.h>
#include <stdlib.h>

#define ROWS 10
#define COLS 10

void generateMaze(char maze[ROWS][COLS]);
void printMaze(char maze[ROWS][COLS]);
int isValid(int x, int y);
void solveMaze(char maze[ROWS][COLS]);

int main() {
    char maze[ROWS][COLS];
    generateMaze(maze);
    printMaze(maze);
    solveMaze(maze);
    return 0;
}

void generateMaze(char maze[ROWS][COLS]) {
    int x, y;
    for (x = 0; x < ROWS; x++) {
        for (y = 0; y < COLS; y++) {
            maze[x][y] = rand() % 2? '.' : '#';
        }
    }
}

void printMaze(char maze[ROWS][COLS]) {
    int x, y;
    for (x = 0; x < ROWS; x++) {
        for (y = 0; y < COLS; y++) {
            printf("%c ", maze[x][y]);
        }
        printf("\n");
    }
}

int isValid(int x, int y) {
    if (x >= 0 && x < ROWS && y >= 0 && y < COLS) {
        return 1;
    }
    return 0;
}

void solveMaze(char maze[ROWS][COLS]) {
    int x = 0, y = 0;
    while (isValid(x, y)) {
        if (maze[x][y] == '.') {
            maze[x][y] = '*';
            x++;
            y++;
        }
        else if (maze[x][y] == '#' && x > 0 && maze[x - 1][y] == '.') {
            maze[x][y] = '*';
            x--;
            y++;
        }
        else if (maze[x][y] == '#' && y > 0 && maze[x][y - 1] == '.') {
            maze[x][y] = '*';
            x++;
            y--;
        }
        else if (maze[x][y] == '#' && x < ROWS - 1 && maze[x + 1][y] == '.') {
            maze[x][y] = '*';
            x++;
            y--;
        }
        else {
            x--;
            y--;
        }
    }
}