//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define WALL 0
#define EMPTY 1
#define MAX_X 20
#define MAX_Y 20

int maze[MAX_X][MAX_Y];
int x, y;

void generate_maze() {
    srand(time(NULL));
    int i, j;
    int start_x, start_y;
    int end_x, end_y;
    
    // Find start and end positions
    start_x = rand() % MAX_X;
    start_y = rand() % MAX_Y;
    end_x = start_x;
    end_y = start_y;
    
    while (start_x == end_x || start_y == end_y) {
        start_x = rand() % MAX_X;
        start_y = rand() % MAX_Y;
    }
    
    // Build maze walls
    for (i = 0; i < MAX_X; i++) {
        for (j = 0; j < MAX_Y; j++) {
            maze[i][j] = EMPTY;
        }
    }
    maze[start_x][start_y] = WALL;
    maze[end_x][end_y] = WALL;
    
    // Fill in walls
    for (i = 0; i < MAX_X; i++) {
        for (j = 0; j < MAX_Y; j++) {
            if (maze[i][j] == EMPTY) {
                if (i == start_x || i == end_x || j == start_y || j == end_y) {
                    maze[i][j] = WALL;
                }
            }
        }
    }
    
    // Fill in remaining walls
    for (i = 0; i < MAX_X; i++) {
        for (j = 0; j < MAX_Y; j++) {
            if (maze[i][j] == EMPTY && (i > 0 && maze[i-1][j] == WALL) && (i < MAX_X-1 && maze[i+1][j] == WALL) && (j > 0 && maze[i][j-1] == WALL) && (j < MAX_Y-1 && maze[i][j+1] == WALL)) {
                maze[i][j] = WALL;
            }
        }
    }
}

int main() {
    int i, j;
    generate_maze();
    
    for (i = 0; i < MAX_X; i++) {
        for (j = 0; j < MAX_Y; j++) {
            printf("%c", maze[i][j] == WALL? 'W' : '.');
        }
        printf("\n");
    }
    return 0;
}