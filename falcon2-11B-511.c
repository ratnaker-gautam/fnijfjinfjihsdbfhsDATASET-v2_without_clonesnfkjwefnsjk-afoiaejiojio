//Falcon2-11B DATASET v1.0 Category: Memory Game ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 3
#define COLS 3

int main() {
    int i, j, k;
    int matrix[ROWS][COLS] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };

    int random_index1, random_index2;
    int turns = 0;

    while (1) {
        printf("\nTurns: %d\n", turns);
        printf("Matrix:\n");
        for (i = 0; i < ROWS; i++) {
            for (j = 0; j < COLS; j++) {
                printf("%3d ", matrix[i][j]);
            }
            printf("\n");
        }
        printf("\n");

        random_index1 = rand() % ROWS;
        random_index2 = rand() % ROWS;

        while (random_index1 == random_index2) {
            random_index2 = rand() % ROWS;
        }

        printf("Row 1: %d, Row 2: %d\n", random_index1, random_index2);

        if (matrix[random_index1][random_index2] == 0) {
            matrix[random_index1][random_index2] = turns;
            printf("You guessed correctly!\n");
            turns++;
        } else {
            printf("You guessed wrong!\n");
        }

        printf("Matrix:\n");
        for (i = 0; i < ROWS; i++) {
            for (j = 0; j < COLS; j++) {
                printf("%3d ", matrix[i][j]);
            }
            printf("\n");
        }
        printf("\n");
    }

    return 0;
}