//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WALL 'X'
#define OPEN 'O'
#define MAX_ROWS 20
#define MAX_COLS 20

int main() {
    // Set random seed for reproducibility
    srand(time(NULL));

    // Create maze matrix
    char maze[MAX_ROWS][MAX_COLS] = {0};

    // Fill the maze matrix with WALL characters
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            maze[i][j] = WALL;
        }
    }

    // Find starting and ending points
    int startX = rand() % (MAX_COLS - 1) + 1;
    int startY = rand() % (MAX_ROWS - 1) + 1;
    int endX = rand() % (MAX_COLS - 1) + 1;
    int endY = rand() % (MAX_ROWS - 1) + 1;

    // Create starting and ending points
    maze[startY][startX] = OPEN;
    maze[endY][endX] = OPEN;

    // Fill the maze with OPEN and WALL characters
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            if (i == startY && j == startX) {
                maze[i][j] = OPEN;
            }
            else if (i == endY && j == endX) {
                maze[i][j] = OPEN;
            }
            else {
                maze[i][j] = WALL;
            }
        }
    }

    // Print the maze matrix
    printf("Maze Matrix:\n");
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }

    // Find path from start to end using Dijkstra's algorithm
    int startX2 = startX;
    int startY2 = startY;
    int endX2 = endX;
    int endY2 = endY;
    int visited[MAX_ROWS][MAX_COLS] = {0};
    int distance[MAX_ROWS][MAX_COLS] = {0};

    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            if (maze[i][j] == OPEN) {
                distance[i][j] = 1;
            }
        }
    }

    distance[startY2][startX2] = 0;

    for (int k = 0; k < MAX_ROWS; k++) {
        for (int l = 0; l < MAX_COLS; l++) {
            if (maze[k][l] == OPEN) {
                if (distance[k][l] > distance[startY2][startX2] + 1) {
                    distance[k][l] = distance[startY2][startX2] + 1;
                }
            }
        }
    }

    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            if (distance[i][j] == distance[startY2][startX2] + 1) {
                visited[i][j] = 1;
            }
        }
    }

    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            if (distance[i][j] == distance[startY2][startX2] + 1) {
                if (maze[i][j] == OPEN) {
                    if (i == endY2 && j == endX2) {
                        printf("Path found from (%d, %d) to (%d, %d):\n", startX2, startY2, endX2, endY2);
                    }
                    else {
                        printf("Path found from (%d, %d) to (%d, %d) via (%d, %d):\n", startX2, startY2, endX2, endY2, i, j);
                    }
                }
            }
        }
    }

    return 0;
}