//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: genious
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#define ROWS 10
#define COLS 10

void printMaze(char maze[ROWS][COLS]) {
    for(int i=0;i<ROWS;i++) {
        for(int j=0;j<COLS;j++) {
            if(maze[i][j] == 1) {
                printf("  ");
            }
            else {
                printf("██");
            }
        }
        printf("\n");
    }
}

void generateMaze(char maze[ROWS][COLS]) {
    srand(time(NULL));
    for(int i=0;i<ROWS;i++) {
        for(int j=0;j<COLS;j++) {
            maze[i][j] = rand()%2;
        }
    }
    int x = rand()%ROWS;
    int y = rand()%COLS;
    maze[x][y] = 1;
    int count = 0;
    while(count < 5000) {
        int dx[] = {0, 0, 1, -1};
        int dy[] = {1, -1, 0, 0};
        int nx = x + dx[rand()%4];
        int ny = y + dy[rand()%4];
        if(nx >= 0 && nx < ROWS && ny >= 0 && ny < COLS && maze[nx][ny] == 1) {
            maze[x][y] = 1;
            x = nx;
            y = ny;
        }
        else {
            count++;
        }
    }
}

int main() {
    char maze[ROWS][COLS];
    generateMaze(maze);
    printMaze(maze);
    return 0;
}