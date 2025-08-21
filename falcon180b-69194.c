//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: surrealist
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

int maze[10][10];
int visited[10][10] = {0};
int startX, startY, endX, endY;
int path[10][10];
int pathLength = 0;
int directions[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};

void generateMaze() {
    int i, j;
    for(i=0;i<10;i++) {
        for(j=0;j<10;j++) {
            maze[i][j] = rand() % 2;
        }
    }
    startX = rand() % 10;
    startY = rand() % 10;
    while(maze[startX][startY]) {
        startX = rand() % 10;
        startY = rand() % 10;
    }
    endX = rand() % 10;
    endY = rand() % 10;
    while(maze[endX][endY]) {
        endX = rand() % 10;
        endY = rand() % 10;
    }
    maze[startX][startY] = 1;
    maze[endX][endY] = 2;
}

void dfs(int x, int y) {
    visited[x][y] = 1;
    int i;
    for(i=0;i<4;i++) {
        int newX = x + directions[i][0];
        int newY = y + directions[i][1];
        if(newX >= 0 && newX < 10 && newY >= 0 && newY < 10 && maze[newX][newY] == 0 &&!visited[newX][newY]) {
            path[pathLength][0] = x;
            path[pathLength][1] = y;
            pathLength++;
            dfs(newX, newY);
        }
    }
}

int main() {
    srand(time(0));
    generateMaze();
    dfs(startX, startY);
    int i;
    for(i=pathLength-1;i>=0;i--) {
        maze[path[i][0]][path[i][1]] = 3;
    }
    for(i=0;i<10;i++) {
        for(int j=0;j<10;j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }
    return 0;
}