//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20

void generateMaze(char maze[ROWS][COLS]);
void printMaze(const char maze[ROWS][COLS]);
int move(int x, int y, int dx, int dy, char maze[ROWS][COLS]);

int main() {
    srand(time(NULL));
    char maze[ROWS][COLS];
    generateMaze(maze);
    printMaze(maze);

    int playerX = 0;
    int playerY = 0;
    while (1) {
        system("clear");
        printMaze(maze);
        if (move(playerX, playerY, 0, 1, maze)) {
            playerY++;
        } else if (move(playerX, playerY, 0, -1, maze)) {
            playerY--;
        } else if (move(playerX, playerY, 1, 0, maze)) {
            playerX++;
        } else if (move(playerX, playerY, -1, 0, maze)) {
            playerX--;
        }
    }

    return 0;
}

void generateMaze(char maze[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            maze[i][j] = rand() % 2? '.' : '#';
        }
    }
}

void printMaze(const char maze[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int move(int x, int y, int dx, int dy, char maze[ROWS][COLS]) {
    int nx = x + dx;
    int ny = y + dy;
    if (nx >= 0 && nx < COLS && ny >= 0 && ny < ROWS && maze[ny][nx]!= '#') {
        return 1;
    }
    return 0;
}