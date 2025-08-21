//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_COINS 100
#define MAX_VALUES 1000

int main() {
    int numCoins, coinValues[MAX_COINS], numValues, values[MAX_VALUES], i, j;
    int maxValue = 0;
    int coinIndex = 0;
    int valueIndex = 0;

    // Initialize coin values
    for (i = 0; i < numCoins; i++) {
        coinValues[i] = rand() % MAX_VALUES;
    }

    // Sort coin values in descending order
    for (i = 0; i < numCoins; i++) {
        for (j = i + 1; j < numCoins; j++) {
            if (coinValues[i] < coinValues[j]) {
                int temp = coinValues[i];
                coinValues[i] = coinValues[j];
                coinValues[j] = temp;
            }
        }
    }

    // Initialize values to be made
    for (i = 0; i < numValues; i++) {
        values[i] = rand() % MAX_VALUES;
    }

    // Initialize maximum value made so far
    maxValue = 0;

    // Greedy algorithm to make maximum value using minimum coins
    for (i = 0; i < numValues; i++) {
        for (j = coinIndex; j < numCoins; j++) {
            if (coinValues[j] <= values[i]) {
                int newValue = values[i] - coinValues[j];
                if (newValue > maxValue) {
                    maxValue = newValue;
                    valueIndex = i;
                    coinIndex = j;
                }
            }
        }
    }

    // Print results
    printf("Maximum value made: %d\n", maxValue);
    printf("Coins used:");
    for (i = 0; i < coinIndex; i++) {
        printf(" %d", coinValues[i]);
    }
    printf("\n");

    return 0;
}