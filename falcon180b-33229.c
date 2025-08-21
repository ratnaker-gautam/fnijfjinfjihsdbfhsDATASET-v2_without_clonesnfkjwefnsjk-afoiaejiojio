//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_COINS 5
#define MAX_NUM_VALUES 10

int main() {
    int numCoins, numValues;
    int values[MAX_NUM_VALUES];
    int coins[MAX_NUM_COINS];
    int i, j;

    // Initialize random seed
    srand(time(NULL));

    // Generate random number of coins
    numCoins = rand() % MAX_NUM_COINS + 1;

    // Generate random coin values
    for (i = 0; i < numCoins; i++) {
        coins[i] = rand() % 1000 + 1;
    }

    // Generate random number of values to make change for
    numValues = rand() % MAX_NUM_VALUES + 1;

    // Generate random values
    for (i = 0; i < numValues; i++) {
        values[i] = rand() % 1000 + 1;
    }

    // Initialize minimum number of coins to make change for each value
    int minCoins[MAX_NUM_VALUES];
    for (i = 0; i < numValues; i++) {
        minCoins[i] = 1000000;
    }

    // Greedy algorithm to find minimum number of coins to make change for each value
    for (i = 0; i < numCoins; i++) {
        for (j = 0; j < numValues; j++) {
            if (values[j] >= coins[i]) {
                int numCoinsUsed = 1;
                int remainingValue = values[j] - coins[i];

                while (remainingValue > 0) {
                    int index = rand() % numCoins;
                    while (index == i) {
                        index = rand() % numCoins;
                    }
                    if (coins[index] <= remainingValue) {
                        numCoinsUsed++;
                        remainingValue -= coins[index];
                    }
                }

                if (numCoinsUsed < minCoins[j]) {
                    minCoins[j] = numCoinsUsed;
                }
            }
        }
    }

    // Print results
    printf("Number of coins: %d\n", numCoins);
    for (i = 0; i < numValues; i++) {
        printf("Value %d requires %d coins (minimum).\n", values[i], minCoins[i]);
    }

    return 0;
}