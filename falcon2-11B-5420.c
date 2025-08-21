//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Function to generate a random maze
void generateMaze(int maze[100][100]) {
    int i, j, k, x1, y1, x2, y2, r1, r2;
    for (i = 0; i < 100; i++) {
        for (j = 0; j < 100; j++) {
            maze[i][j] = 1;
        }
    }
    srand(time(0));
    for (i = 0; i < 100; i++) {
        for (j = 0; j < 100; j++) {
            if (maze[i][j] == 1) {
                for (k = 0; k < 8; k++) {
                    x1 = i + rand() % 2 - 1;
                    y1 = j + rand() % 2 - 1;
                    x2 = i + rand() % 2 - 1;
                    y2 = j + rand() % 2 - 1;
                    if (x1!= x2 && y1!= y2) {
                        r1 = rand() % 2 - 1;
                        r2 = rand() % 2 - 1;
                        if (r1 == 0 && r2 == 0) {
                            maze[x1][y1] = 0;
                            maze[x2][y2] = 0;
                        } else if (r1 == 0 && r2 == 1) {
                            maze[x1][y1] = 0;
                            maze[x2][y2] = 1;
                        } else if (r1 == 1 && r2 == 0) {
                            maze[x1][y1] = 1;
                            maze[x2][y2] = 0;
                        } else if (r1 == 1 && r2 == 1) {
                            maze[x1][y1] = 1;
                            maze[x2][y2] = 1;
                        }
                    }
                }
            }
        }
    }
}

// Function to print the maze
void printMaze(int maze[100][100]) {
    int i, j;
    for (i = 0; i < 100; i++) {
        for (j = 0; j < 100; j++) {
            if (maze[i][j] == 0) {
                printf(".");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}

int main() {
    int maze[100][100];
    generateMaze(maze);
    printMaze(maze);
    return 0;
}