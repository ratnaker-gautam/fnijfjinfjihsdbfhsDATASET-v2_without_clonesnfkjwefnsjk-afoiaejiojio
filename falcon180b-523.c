//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define END 'E'
#define EMPTY '.'
#define WALL '#'

void generateMaze(char maze[SIZE][SIZE]);
void printMaze(char maze[SIZE][SIZE]);
int checkWin(char maze[SIZE][SIZE]);
void findPath(char maze[SIZE][SIZE]);

int main() {
    srand(time(NULL));
    char maze[SIZE][SIZE];
    generateMaze(maze);
    printMaze(maze);
    findPath(maze);
    return 0;
}

void generateMaze(char maze[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            maze[i][j] = WALL;
        }
    }
    maze[0][0] = EMPTY;
    int count = 1;
    while (count < SIZE * SIZE - 1) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;
        if (maze[x][y] == WALL) {
            maze[x][y] = EMPTY;
            count++;
        }
    }
    maze[SIZE - 1][SIZE - 1] = END;
}

void printMaze(char maze[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

int checkWin(char maze[SIZE][SIZE]) {
    int x = SIZE - 1;
    int y = SIZE - 1;
    while (x >= 0 && y >= 0 && maze[x][y]!= END) {
        if (maze[x][y] == EMPTY) {
            return 0;
        }
        x--;
        y--;
    }
    return 1;
}

void findPath(char maze[SIZE][SIZE]) {
    int startX = 0;
    int startY = 0;
    int endX = SIZE - 1;
    int endY = SIZE - 1;
    while (startY < endY) {
        int i;
        for (i = startX; i < endX; i++) {
            if (maze[i][startY] == EMPTY) {
                startX = i;
                break;
            }
        }
        for (i = endX; i >= startX; i--) {
            if (maze[i][endY] == EMPTY) {
                endX = i;
                break;
            }
        }
        for (i = startY; i <= endY; i++) {
            if (maze[startX][i] == EMPTY && maze[endX][i] == EMPTY) {
                maze[startX][i] = '*';
                maze[endX][i] = '*';
                startY++;
                break;
            }
        }
    }
}