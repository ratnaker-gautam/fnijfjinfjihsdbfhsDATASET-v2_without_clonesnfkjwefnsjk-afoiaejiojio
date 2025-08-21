//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 10
#define MOVES 4

void generateMaze(char maze[SIZE][SIZE]);
void printMaze(const char maze[SIZE][SIZE]);
int checkWin(int x, int y);
void moveRobot(char maze[SIZE][SIZE], int *x, int *y, char dir);

int main() {
    srand(time(0));
    char maze[SIZE][SIZE];
    generateMaze(maze);
    int x = 0, y = 0;
    char dir = 'R';
    while (1) {
        system("clear");
        printMaze(maze);
        moveRobot(maze, &x, &y, dir);
        if (checkWin(x, y)) {
            printf("Congratulations! You won!\n");
            break;
        }
    }
    return 0;
}

void generateMaze(char maze[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            maze[i][j] = rand() % 2? '.' : '#';
        }
    }
    int startX = rand() % SIZE;
    int startY = rand() % SIZE;
    while (maze[startX][startY]!= '.') {
        startX = rand() % SIZE;
        startY = rand() % SIZE;
    }
    maze[startX][startY] = 'R';
}

void printMaze(const char maze[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int checkWin(int x, int y) {
    return x == SIZE - 1 && y == SIZE - 1;
}

void moveRobot(char maze[SIZE][SIZE], int *x, int *y, char dir) {
    int nx = *x, ny = *y;
    switch (dir) {
        case 'U': --nx; break;
        case 'D': ++nx; break;
        case 'L': --ny; break;
        case 'R': ++ny; break;
    }
    if (maze[nx][ny] == '.') {
        *x = nx;
        *y = ny;
        maze[*x][*y] = 'R';
    }
}