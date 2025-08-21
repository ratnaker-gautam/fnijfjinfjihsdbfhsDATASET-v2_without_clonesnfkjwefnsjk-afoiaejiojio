//GPT-4o-mini DATASET v1.0 Category: Dice Roller ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_ROLLS 1000
#define DICE_SIDES 6
#define MAX_VALUE DICE_SIDES

void calculateStatistics(int rolls[], int numRolls, double *mean, double *median, int *mode, double *stddev) {
    int frequency[MAX_VALUE + 1] = {0};
    double sum = 0.0;
    double sumSquares = 0.0;

    // Calculate mean
    for (int i = 0; i < numRolls; i++) {
        sum += rolls[i];
        frequency[rolls[i]]++;
        sumSquares += rolls[i] * rolls[i];
    }
    *mean = sum / numRolls;

    // Calculate mode
    int maxFrequency = 0;
    for (int i = 1; i <= MAX_VALUE; i++) {
        if (frequency[i] > maxFrequency) {
            maxFrequency = frequency[i];
            *mode = i;
        }
    }

    // Calculate median
    int sortedRolls[NUM_ROLLS];
    memcpy(sortedRolls, rolls, numRolls * sizeof(int));
    for (int i = 0; i < numRolls - 1; i++) {
        for (int j = i + 1; j < numRolls; j++) {
            if (sortedRolls[i] > sortedRolls[j]) {
                int temp = sortedRolls[i];
                sortedRolls[i] = sortedRolls[j];
                sortedRolls[j] = temp;
            }
        }
    }
    if (numRolls % 2 == 0) {
        *median = (sortedRolls[numRolls / 2 - 1] + sortedRolls[numRolls / 2]) / 2.0;
    } else {
        *median = sortedRolls[numRolls / 2];
    }

    // Calculate standard deviation
    *stddev = sqrt((sumSquares / numRolls) - (*mean * *mean));
}

void rollDice(int rolls[], int numRolls) {
    for (int i = 0; i < numRolls; i++) {
        rolls[i] = rand() % DICE_SIDES + 1;
    }
}

int main() {
    int rolls[NUM_ROLLS];
    double mean, median, stddev;
    int mode;

    srand(time(NULL)); // Seed for random number generation

    // Rolling dice
    rollDice(rolls, NUM_ROLLS);

    // Calculate statistics
    calculateStatistics(rolls, NUM_ROLLS, &mean, &median, &mode, &stddev);

    // Print results
    printf("Dice Rolling Statistics (over %d rolls):\n", NUM_ROLLS);
    printf("------------------------------------------------\n");
    printf("Mean: %.2f\n", mean);
    printf("Median: %.2f\n", median);
    printf("Mode: %d\n", mode);
    printf("Standard Deviation: %.2f\n", stddev);
    printf("------------------------------------------------\n");
    printf("Roll Outcomes:\n");
    for (int i = 0; i < NUM_ROLLS; i++) {
        printf("%d ", rolls[i]);
        if ((i + 1) % 20 == 0) {
            printf("\n");
        }
    }
    printf("\n");

    return 0;
}