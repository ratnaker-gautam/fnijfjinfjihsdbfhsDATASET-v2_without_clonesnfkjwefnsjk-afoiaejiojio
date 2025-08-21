//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 20

char maze[SIZE][SIZE]; // Maze Array
int start[2], end[2]; // Start and End Coordinates
int path[SIZE][SIZE]; // Path Array

void generateMaze() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            maze[i][j] = rand() % 2 == 0? '.' : '#'; // Generate Random Maze
        }
    }
    start[0] = rand() % SIZE;
    start[1] = rand() % SIZE;
    do {
        end[0] = rand() % SIZE;
        end[1] = rand() % SIZE;
    } while (start[0] == end[0] && start[1] == end[1]);
    maze[start[0]][start[1]] = 'S';
    maze[end[0]][end[1]] = 'E';
}

void printMaze() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int isValid(int x, int y) {
    if (x >= 0 && x < SIZE && y >= 0 && y < SIZE && maze[x][y]!= '#') {
        return 1;
    }
    return 0;
}

void dfs(int x, int y) {
    path[x][y] = 1;
    int directions[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
    int k;
    for (k = 0; k < 4; k++) {
        int newX = x + directions[k][0];
        int newY = y + directions[k][1];
        if (isValid(newX, newY) && path[newX][newY] == 0) {
            dfs(newX, newY);
        }
    }
}

int main() {
    srand(time(NULL));
    generateMaze();
    printMaze();
    dfs(start[0], start[1]);
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (path[i][j] == 1) {
                printf("*");
            } else {
                printf("%c", maze[i][j]);
            }
        }
        printf("\n");
    }
    return 0;
}