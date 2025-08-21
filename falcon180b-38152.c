//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20

void createMaze(char maze[ROWS][COLS]);
void printMaze(const char maze[ROWS][COLS]);
int move(int x, int y, int dx, int dy, char maze[ROWS][COLS]);

int main(void) {
    char maze[ROWS][COLS];

    srand(time(NULL));
    createMaze(maze);
    printMaze(maze);

    int playerX = 0;
    int playerY = 0;

    while (1) {
        system("clear");
        printMaze(maze);

        char key;
        if (scanf(" %c", &key)!= 1 || key!= 'w' && key!= 'a' && key!='s' && key!= 'd') {
            continue;
        }

        int newX = playerX;
        int newY = playerY;

        switch (key) {
            case 'w':
                newY--;
                break;
            case 'a':
                newX--;
                break;
            case's':
                newY++;
                break;
            case 'd':
                newX++;
                break;
        }

        if (move(playerX, playerY, newX, newY, maze)) {
            playerX = newX;
            playerY = newY;
        }
    }

    return 0;
}

void createMaze(char maze[ROWS][COLS]) {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            maze[i][j] = rand() % 2? '.' : '#';
        }
    }

    // Set start and exit points
    maze[0][0] = '.';
    maze[ROWS - 1][COLS - 1] = 'E';
}

void printMaze(const char maze[ROWS][COLS]) {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int move(int x, int y, int dx, int dy, char maze[ROWS][COLS]) {
    int nx = x + dx;
    int ny = y + dy;

    if (nx < 0 || nx >= COLS || ny < 0 || ny >= ROWS) {
        return 0;
    }

    if (maze[ny][nx] == '#') {
        return 0;
    }

    return 1;
}