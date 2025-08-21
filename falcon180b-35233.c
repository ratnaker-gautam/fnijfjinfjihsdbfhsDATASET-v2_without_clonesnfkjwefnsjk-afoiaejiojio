//Falcon-180B DATASET v1.0 Category: Educational ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 10
#define NUM_COLS 10

int main() {
    int maze[NUM_ROWS][NUM_COLS];
    int playerRow = 0, playerCol = 0;
    int exitRow = NUM_ROWS - 1, exitCol = NUM_COLS - 1;
    int walls = 0;

    srand(time(NULL));
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            maze[i][j] = rand() % 2;
            if (maze[i][j] == 1) {
                walls++;
            }
        }
    }

    printf("Maze generated with %d walls:\n", walls);

    while (playerRow!= exitRow || playerCol!= exitCol) {
        system("clear");
        for (int i = 0; i < NUM_ROWS; i++) {
            for (int j = 0; j < NUM_COLS; j++) {
                if (i == playerRow && j == playerCol) {
                    printf("@");
                } else if (i == exitRow && j == exitCol) {
                    printf("E");
                } else if (maze[i][j] == 1) {
                    printf("#");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }
        if (playerRow < exitRow) {
            playerRow++;
        } else if (playerRow > exitRow) {
            playerRow--;
        }
        if (playerCol < exitCol) {
            playerCol++;
        } else if (playerCol > exitCol) {
            playerCol--;
        }
    }

    printf("\nYou have reached the exit!\n");

    return 0;
}