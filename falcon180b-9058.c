//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROW 10
#define COL 10

void createMaze(char maze[ROW][COL]);
void printMaze(char maze[ROW][COL]);
int checkWin(int x, int y);
void movePlayer(char maze[ROW][COL], int *x, int *y);

int main() {
    srand(time(NULL));
    char maze[ROW][COL];
    int playerX = 0, playerY = 0;

    createMaze(maze);
    printMaze(maze);

    while (!checkWin(playerX, playerY)) {
        movePlayer(maze, &playerX, &playerY);
        printMaze(maze);
    }

    printf("Congratulations! You have reached the end of the maze.\n");
    return 0;
}

void createMaze(char maze[ROW][COL]) {
    int x, y;

    for (x = 0; x < ROW; x++) {
        for (y = 0; y < COL; y++) {
            maze[x][y] = rand() % 2? '.' : '#';
        }
    }

    // Set start and end points
    maze[0][0] = '.';
    maze[ROW - 1][COL - 1] = 'E';
}

void printMaze(char maze[ROW][COL]) {
    int x, y;

    for (x = 0; x < ROW; x++) {
        for (y = 0; y < COL; y++) {
            printf("%c", maze[x][y]);
        }
        printf("\n");
    }
}

int checkWin(int x, int y) {
    return x == COL - 1 && y == ROW - 1;
}

void movePlayer(char maze[ROW][COL], int *x, int *y) {
    int dx, dy;

    if (maze[*x][*y] == '.') {
        dx = 0;
        dy = 1;
    } else if (maze[*x][*y] == '|') {
        dx = 1;
        dy = 0;
    } else if (maze[*x][*y] == '-') {
        dx = 0;
        dy = -1;
    } else if (maze[*x][*y] == '\\') {
        dx = -1;
        dy = 0;
    } else {
        return;
    }

    if (maze[*x + dx][*y + dy] == '.') {
        *x += dx;
        *y += dy;
    }
}