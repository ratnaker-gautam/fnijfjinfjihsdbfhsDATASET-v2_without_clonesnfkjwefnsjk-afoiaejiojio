//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to create a maze
void generateMaze(int m[20][20], int startx, int starty, int endx, int endy) {
    srand(time(0)); // Seed random number generator

    // Start at random position
    int randx = rand() % 20;
    int randy = rand() % 20;
    int maze[20][20];

    // Create the maze
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            maze[i][j] = 0;
        }
    }

    // Create walls
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            if (i == 0 || i == 19 || j == 0 || j == 19) {
                maze[i][j] = 1;
            }
        }
    }

    // Create paths
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            if (i == startx && j == starty) {
                maze[i][j] = 2;
            }
            else if (i == endx && j == endy) {
                maze[i][j] = 3;
            }
            else if (maze[i][j] == 0 && (rand() % 2 == 0)) {
                maze[i][j] = 1;
            }
        }
    }

    // Copy maze to m
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            m[i][j] = maze[i][j];
        }
    }
}

// Function to print the maze
void printMaze(int maze[20][20]) {
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            if (maze[i][j] == 0) {
                printf(".");
            }
            else if (maze[i][j] == 1) {
                printf("#");
            }
            else if (maze[i][j] == 2) {
                printf("*");
            }
            else if (maze[i][j] == 3) {
                printf("S");
            }
            else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    int m[20][20]; // Maze array

    // Create maze
    generateMaze(m, 0, 0, 19, 19);

    // Print maze
    printMaze(m);

    return 0;
}