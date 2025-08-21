//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WIDTH 50
#define MAX_HEIGHT 50

int maze[MAX_WIDTH][MAX_HEIGHT];
int start[2] = {0, 0};
int end[2] = {MAX_WIDTH-1, MAX_HEIGHT-1};

void generateMaze() {
    int i, j;
    int visited[MAX_WIDTH][MAX_HEIGHT] = {0};
    
    for (i = 0; i < MAX_WIDTH; i++) {
        for (j = 0; j < MAX_HEIGHT; j++) {
            if (i == start[0] && j == start[1])
                maze[i][j] = 1;
            else if (i == end[0] && j == end[1])
                maze[i][j] = 2;
            else if (visited[i][j] == 0) {
                maze[i][j] = 3;
                visited[i][j] = 1;
                if (i > 0 && j > 0)
                    generateMaze();
            }
        }
    }
}

void printMaze() {
    int i, j;
    
    for (i = 0; i < MAX_WIDTH; i++) {
        for (j = 0; j < MAX_HEIGHT; j++) {
            if (maze[i][j] == 1)
                printf("S");
            else if (maze[i][j] == 2)
                printf("E");
            else if (maze[i][j] == 3)
                printf("M");
            else
                printf(" ");
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    generateMaze();
    printMaze();
    return 0;
}