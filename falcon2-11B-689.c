//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_OF_ROWS 10
#define NUM_OF_COLUMNS 10

int main() {
    int rows[NUM_OF_ROWS], columns[NUM_OF_COLUMNS];
    int i, j;
    int num_of_balls_drawn = 0;
    int num_of_winners = 0;
    int bingo[NUM_OF_ROWS][NUM_OF_COLUMNS];

    // Initialize the bingo matrix
    for (i = 0; i < NUM_OF_ROWS; i++) {
        for (j = 0; j < NUM_OF_COLUMNS; j++) {
            bingo[i][j] = 0;
        }
    }

    // Generate random numbers for the balls
    for (i = 0; i < NUM_OF_COLUMNS; i++) {
        srand(time(NULL));
        for (j = 0; j < NUM_OF_ROWS; j++) {
            columns[i] = (rand() % (NUM_OF_COLUMNS - i)) + i;
            rows[i] = (rand() % (NUM_OF_ROWS - j)) + j;
            bingo[rows[i]][columns[i]] = 1;
            num_of_balls_drawn++;
        }
    }

    // Check for bingo
    for (i = 0; i < NUM_OF_ROWS; i++) {
        for (j = 0; j < NUM_OF_COLUMNS; j++) {
            if (bingo[i][j] == 1) {
                num_of_winners++;
                printf("%d %d \n", i, j);
            }
        }
    }

    if (num_of_winners > 0) {
        printf("Bingo!\n");
    } else {
        printf("No Bingo\n");
    }

    return 0;
}