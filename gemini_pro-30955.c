//GEMINI-pro DATASET v1.0 Category: Dice Roller ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_DICE 5
#define NUM_SIDES 6
#define NUM_ROLLS 10000

int main(void) {
    // Initialize random number generator
    srand(time(NULL));

    // Initialize array to store roll counts
    int roll_counts[NUM_SIDES][NUM_DICE];
    for (int i = 0; i < NUM_SIDES; i++) {
        for (int j = 0; j < NUM_DICE; j++) {
            roll_counts[i][j] = 0;
        }
    }

    // Roll dice and count results
    for (int i = 0; i < NUM_ROLLS; i++) {
        int roll_sum = 0;
        for (int j = 0; j < NUM_DICE; j++) {
            int roll = rand() % NUM_SIDES + 1;
            roll_sum += roll;
            roll_counts[roll - 1][j]++;
        }
    }

    // Calculate probabilities
    double probabilities[NUM_SIDES][NUM_DICE];
    for (int i = 0; i < NUM_SIDES; i++) {
        for (int j = 0; j < NUM_DICE; j++) {
            probabilities[i][j] = (double)roll_counts[i][j] / NUM_ROLLS;
        }
    }

    // Print results
    printf("Roll Probabilities for %d Dice with %d Sides\n", NUM_DICE, NUM_SIDES);
    printf("------------------------------------------\n");
    printf("Roll\t");
    for (int i = 0; i < NUM_DICE; i++) {
        printf("Die %d\t", i + 1);
    }
    printf("\n");
    for (int i = 0; i < NUM_SIDES; i++) {
        printf("%d\t", i + 1);
        for (int j = 0; j < NUM_DICE; j++) {
            printf("%.4f\t", probabilities[i][j]);
        }
        printf("\n");
    }

    return 0;
}