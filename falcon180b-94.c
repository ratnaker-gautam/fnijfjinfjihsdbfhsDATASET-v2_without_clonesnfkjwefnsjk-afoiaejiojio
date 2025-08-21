//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int maze[20][20];
int startX, startY, endX, endY;
int path[20][20];
int pathLength = 0;

void generateMaze() {
    int i, j;
    for(i = 0; i < 20; i++) {
        for(j = 0; j < 20; j++) {
            maze[i][j] = rand() % 2;
        }
    }
    startX = rand() % 20;
    startY = rand() % 20;
    endX = rand() % 20;
    endY = rand() % 20;
    maze[startX][startY] = 1;
    maze[endX][endY] = 2;
}

void printMaze() {
    int i, j;
    for(i = 0; i < 20; i++) {
        for(j = 0; j < 20; j++) {
            if(maze[i][j] == 1) {
                printf(" ");
            } else if(maze[i][j] == 2) {
                printf("X");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}

void findPath() {
    int i, j;
    int x = startX, y = startY;
    path[x][y] = 1;
    while(x!= endX || y!= endY) {
        if(maze[x][y] == 0) {
            if(x > endX) {
                y--;
            } else if(x < endX) {
                y++;
            } else if(y > endY) {
                x--;
            } else {
                x++;
            }
        } else if(maze[x][y] == 1) {
            if(y > 0 && maze[x][y-1] == 0) {
                y--;
            } else if(y < 19 && maze[x][y+1] == 0) {
                y++;
            } else if(x > 0 && maze[x-1][y] == 0) {
                x--;
            } else if(x < 19 && maze[x+1][y] == 0) {
                x++;
            }
        }
        path[x][y] = 1;
        pathLength++;
    }
}

int main() {
    srand(time(NULL));
    generateMaze();
    printMaze();
    findPath();
    printf("\nPath length: %d\n", pathLength);
    return 0;
}