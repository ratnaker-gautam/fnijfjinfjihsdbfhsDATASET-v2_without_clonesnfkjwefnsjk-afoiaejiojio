//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30

int maze[ROWS][COLS];
int visited[ROWS][COLS];
int startx, starty, endx, endy;

void generateMaze(int x, int y) {
    int dir[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
    int count = 0;

    while(count < 3) {
        int r = rand() % 4;
        int dx = dir[r][0];
        int dy = dir[r][1];

        int nx = x + dx;
        int ny = y + dy;

        if(nx >= 0 && nx < COLS && ny >= 0 && ny < ROWS && visited[ny][nx] == 0) {
            maze[ny][nx] = 1;
            maze[y][x] = 1;
            visited[ny][nx] = 1;
            visited[y][x] = 1;
            generateMaze(nx, ny);
            count++;
        }
    }
}

void initMaze() {
    srand(time(NULL));

    for(int i=0; i<ROWS; i++) {
        for(int j=0; j<COLS; j++) {
            maze[i][j] = 0;
            visited[i][j] = 0;
        }
    }

    startx = rand() % COLS;
    starty = rand() % ROWS;
    endx = rand() % COLS;
    endy = rand() % ROWS;

    generateMaze(startx, starty);
}

int main() {
    initMaze();

    for(int i=0; i<ROWS; i++) {
        for(int j=0; j<COLS; j++) {
            if(maze[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    return 0;
}