//Falcon-180B DATASET v1.0 Category: Dice Roller ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DICE 100
#define MIN_VALUE 1
#define MAX_VALUE 6

int main(void) {
    int numRolls, i;
    int diceValues[NUM_DICE];
    int totalValue = 0;
    int highestValue = MIN_VALUE;
    int lowestValue = MAX_VALUE;
    int numHighest = 0;
    int numLowest = 0;

    // Seed the random number generator
    srand(time(NULL));

    // Roll the dice NUM_DICE times
    for (i = 0; i < NUM_DICE; i++) {
        diceValues[i] = rand() % (MAX_VALUE - MIN_VALUE + 1) + MIN_VALUE;
        totalValue += diceValues[i];

        // Update highest and lowest values
        if (diceValues[i] > highestValue) {
            highestValue = diceValues[i];
            numHighest = 1;
        } else if (diceValues[i] == highestValue) {
            numHighest++;
        }

        if (diceValues[i] < lowestValue) {
            lowestValue = diceValues[i];
            numLowest = 1;
        } else if (diceValues[i] == lowestValue) {
            numLowest++;
        }
    }

    // Calculate the average value of all dice rolls
    double avgValue = (double) totalValue / NUM_DICE;

    // Print the results
    printf("Rolled %d dice with values ranging from %d to %d.\n", NUM_DICE, MIN_VALUE, MAX_VALUE);
    printf("Total value: %d\n", totalValue);
    printf("Average value: %.2f\n", avgValue);
    printf("Highest value rolled %d times: %d\n", numHighest, highestValue);
    printf("Lowest value rolled %d times: %d\n", numLowest, lowestValue);

    return 0;
}