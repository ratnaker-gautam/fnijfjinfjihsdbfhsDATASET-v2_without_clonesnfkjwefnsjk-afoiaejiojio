//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: enthusiastic
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define ROWS 10
#define COLS 20
#define WALL '#'
#define PATH '.'
#define PLAYER '@'
#define ENEMY 'E'
#define TREASURE '$'

void generateMap(char maze[ROWS][COLS]);
void printMap(char maze[ROWS][COLS]);
int movePlayer(int x, int y, int dx, int dy, char maze[ROWS][COLS]);

int main() {
    srand(time(NULL));
    char maze[ROWS][COLS];
    generateMap(maze);
    printMap(maze);
    int playerX = 0;
    int playerY = 0;
    while(1) {
        system("clear");
        printMap(maze);
        if(movePlayer(playerX, playerY, 0, 1, maze)) {
            playerY++;
        }
        if(movePlayer(playerX, playerY, 0, -1, maze)) {
            playerY--;
        }
        if(movePlayer(playerX, playerY, 1, 0, maze)) {
            playerX++;
        }
        if(movePlayer(playerX, playerY, -1, 0, maze)) {
            playerX--;
        }
        if(playerX == 0 && playerY == 0) {
            break;
        }
    }
    return 0;
}

void generateMap(char maze[ROWS][COLS]) {
    for(int i=0; i<ROWS; i++) {
        for(int j=0; j<COLS; j++) {
            maze[i][j] = WALL;
        }
    }
    int startX = rand() % ROWS;
    int startY = rand() % COLS;
    maze[startX][startY] = PATH;
    int count = 0;
    while(count < 5) {
        int x = rand() % ROWS;
        int y = rand() % COLS;
        if(maze[x][y] == WALL) {
            maze[x][y] = PATH;
            count++;
        }
    }
    int treasureX = rand() % ROWS;
    int treasureY = rand() % COLS;
    maze[treasureX][treasureY] = TREASURE;
}

void printMap(char maze[ROWS][COLS]) {
    for(int i=0; i<ROWS; i++) {
        for(int j=0; j<COLS; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int movePlayer(int x, int y, int dx, int dy, char maze[ROWS][COLS]) {
    int newX = x + dx;
    int newY = y + dy;
    if(newX >= 0 && newX < ROWS && newY >= 0 && newY < COLS && maze[newX][newY]!= WALL) {
        x = newX;
        y = newY;
        return 1;
    }
    return 0;
}