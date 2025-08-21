//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between 1 and MAX_SIZE
int randNum(int MAX_SIZE) {
    return rand() % MAX_SIZE;
}

// Function to generate a maze using DFS algorithm
void generateMaze(int maze[100][100], int rows, int cols, int startX, int startY, int endX, int endY) {
    int i, j;
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            if (i == startX && j == startY) {
                maze[i][j] = 1;
            } else if (i == endX && j == endY) {
                maze[i][j] = -1;
            } else {
                maze[i][j] = 0;
            }
        }
    }

    // Generate maze using DFS algorithm
    int queue[100];
    int front = 0;
    queue[front] = startX * cols + startY;
    while (front > -1) {
        int current = queue[front--];
        int x = current / cols;
        int y = current % cols;

        if (maze[x][y] == 0) {
            maze[x][y] = 1;

            if (x!= endX || y!= endY) {
                int nx = x + 1;
                int ny = y;
                if (nx < cols && maze[x + 1][ny] == 0) {
                    queue[++front] = (nx * cols) + ny;
                }

                nx = x - 1;
                ny = y;
                if (nx >= 0 && maze[x - 1][ny] == 0) {
                    queue[++front] = (nx * cols) + ny;
                }

                nx = x;
                ny = y + 1;
                if (ny < rows && maze[x][ny + 1] == 0) {
                    queue[++front] = (nx * cols) + ny;
                }

                nx = x;
                ny = y - 1;
                if (ny >= 0 && maze[x][ny - 1] == 0) {
                    queue[++front] = (nx * cols) + ny;
                }
            }
        }
    }
}

int main() {
    int rows = 20, cols = 20;
    int maze[rows][cols];

    srand(time(NULL));
    int startX = randNum(cols - 1);
    int startY = randNum(rows - 1);
    int endX = randNum(cols - 1);
    int endY = randNum(rows - 1);

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            maze[i][j] = 0;
        }
    }

    generateMaze(maze, rows, cols, startX, startY, endX, endY);

    printf("Maze generated!\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (maze[i][j] == -1) {
                printf("X");
            } else if (maze[i][j] == 1) {
                printf("O");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
    return 0;
}