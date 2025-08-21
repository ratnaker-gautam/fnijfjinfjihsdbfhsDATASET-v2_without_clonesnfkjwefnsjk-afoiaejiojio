//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: statistical
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#define SIZE 21

void generateMaze(int maze[SIZE][SIZE]);
void printMaze(int maze[SIZE][SIZE]);

int main() {
    int maze[SIZE][SIZE];
    srand(time(NULL));
    generateMaze(maze);
    printMaze(maze);
    return 0;
}

void generateMaze(int maze[SIZE][SIZE]) {
    int x, y, count = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            maze[i][j] = 1;
        }
    }
    maze[0][0] = 0;
    maze[SIZE - 1][SIZE - 1] = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (maze[i][j] == 1) {
                count++;
                if (i > 0 && maze[i - 1][j] == 1) {
                    maze[i][j] = 0;
                    maze[i - 1][j] = 0;
                    maze[i][j + 1] = 0;
                    maze[i - 1][j + 1] = 0;
                } else if (j > 0 && maze[i][j - 1] == 1) {
                    maze[i][j] = 0;
                    maze[i][j - 1] = 0;
                    maze[i + 1][j] = 0;
                    maze[i + 1][j - 1] = 0;
                }
            }
        }
    }
    printf("Total cells: %d\n", count);
}

void printMaze(int maze[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (maze[i][j] == 0) {
                printf("  ");
            } else {
                printf("██");
            }
        }
        printf("\n");
    }
}