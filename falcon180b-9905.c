//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: ultraprecise
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#define SIZE 10

void generateMaze(char maze[SIZE][SIZE]);
void printMaze(char maze[SIZE][SIZE]);
int checkExit(int x, int y);
void solveMaze(char maze[SIZE][SIZE]);

int main() {
    srand(time(0));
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
            maze[x][y] = rand() % 2;
        }
    }
}

void printMaze(char maze[SIZE][SIZE]) {
    int x, y;
    for (x = 0; x < SIZE; x++) {
        for (y = 0; y < SIZE; y++) {
            if (maze[x][y] == 0)
                printf("  ");
            else
                printf("██");
        }
        printf("\n");
    }
}

int checkExit(int x, int y) {
    if (x == 0 || x == SIZE - 1 || y == 0 || y == SIZE - 1)
        return 1;
    else
        return 0;
}

void solveMaze(char maze[SIZE][SIZE]) {
    int x, y, count = 0;
    x = rand() % SIZE;
    y = rand() % SIZE;
    while (!checkExit(x, y)) {
        if (maze[x][y] == 1) {
            count++;
            if (count == 1000) {
                printf("No exit found.\n");
                exit(0);
            }
        }
        x = rand() % SIZE;
        y = rand() % SIZE;
    }
    printf("Exit found at (%d, %d)\n", x, y);
}