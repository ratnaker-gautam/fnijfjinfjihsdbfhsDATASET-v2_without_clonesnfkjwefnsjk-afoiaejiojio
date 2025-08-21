//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: interoperable
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define ROWS 10
#define COLS 10

void createMaze(char maze[ROWS][COLS]);
void printMaze(char maze[ROWS][COLS]);
int checkExit(int x, int y);
void solveMaze(char maze[ROWS][COLS]);

int main() {
    srand(time(0));
    char maze[ROWS][COLS];
    createMaze(maze);
    printMaze(maze);
    solveMaze(maze);
    return 0;
}

void createMaze(char maze[ROWS][COLS]) {
    int i, j;
    for(i=0; i<ROWS; i++) {
        for(j=0; j<COLS; j++) {
            maze[i][j] = rand()%2;
        }
    }
}

void printMaze(char maze[ROWS][COLS]) {
    int i, j;
    for(i=0; i<ROWS; i++) {
        for(j=0; j<COLS; j++) {
            if(maze[i][j] == 0)
                printf("  ");
            else
                printf("██");
        }
        printf("\n");
    }
}

int checkExit(int x, int y) {
    if(x == COLS-1 && y == ROWS-1)
        return 1;
    else
        return 0;
}

void solveMaze(char maze[ROWS][COLS]) {
    int startX = 0, startY = 0, endX = COLS-1, endY = ROWS-1;
    while(!checkExit(startX, startY)) {
        int dir = rand()%4;
        switch(dir) {
            case 0:
                startX--;
                break;
            case 1:
                startY--;
                break;
            case 2:
                startX++;
                break;
            case 3:
                startY++;
                break;
        }
    }
    while(!checkExit(endX, endY)) {
        int dir = rand()%4;
        switch(dir) {
            case 0:
                endX--;
                break;
            case 1:
                endY--;
                break;
            case 2:
                endX++;
                break;
            case 3:
                endY++;
                break;
        }
    }
    int x = startX, y = startY;
    while(x!= endX || y!= endY) {
        int dir = rand()%4;
        switch(dir) {
            case 0:
                x--;
                break;
            case 1:
                y--;
                break;
            case 2:
                x++;
                break;
            case 3:
                y++;
                break;
        }
        if(maze[x][y] == 0) {
            maze[x][y] = 1;
            x = startX;
            y = startY;
        }
    }
}