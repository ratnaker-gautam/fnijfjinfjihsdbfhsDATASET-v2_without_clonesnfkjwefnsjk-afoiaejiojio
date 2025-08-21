//Falcon-180B DATASET v1.0 Category: Educational ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40

void printMaze(char maze[HEIGHT][WIDTH]);
void generateMaze(char maze[HEIGHT][WIDTH]);
int checkExit(int x, int y);
void movePlayer(char maze[HEIGHT][WIDTH], int *x, int *y, char dir);

int main() {
    srand(time(NULL));
    char maze[HEIGHT][WIDTH];
    int playerX = 0, playerY = 0;
    generateMaze(maze);
    while (1) {
        system("clear");
        printMaze(maze);
        movePlayer(maze, &playerX, &playerY, 'w');
        if (checkExit(playerX, playerY)) {
            printf("Congratulations! You have escaped the maze.\n");
            break;
        }
    }
    return 0;
}

void printMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

void generateMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = rand() % 2? '.' : '#';
        }
    }
    int startX = rand() % HEIGHT;
    int startY = rand() % WIDTH;
    while (maze[startX][startY]!= '#') {
        startX = rand() % HEIGHT;
        startY = rand() % WIDTH;
    }
    maze[startX][startY] = 'S';
    maze[HEIGHT - 1][WIDTH - 1] = 'E';
}

int checkExit(int x, int y) {
    return x == WIDTH - 1 && y == HEIGHT - 1;
}

void movePlayer(char maze[HEIGHT][WIDTH], int *x, int *y, char dir) {
    int nx = *x;
    int ny = *y;
    switch (dir) {
        case 'w':
            --ny;
            break;
        case's':
            ++ny;
            break;
        case 'a':
            --nx;
            break;
        case 'd':
            ++nx;
            break;
    }
    if (maze[ny][nx] == '.') {
        *x = nx;
        *y = ny;
    }
}