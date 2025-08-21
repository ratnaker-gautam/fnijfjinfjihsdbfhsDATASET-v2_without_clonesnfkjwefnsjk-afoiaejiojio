//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NUM_COINS 100
#define MAX_VALUE 1000

// Function to find the minimum number of coins to make a given sum
int findMinimumCoins(int coins[], int numCoins, int targetValue) {
    int i, j, minCoins = 0;

    // Initialize the table with all zeros
    int dpTable[targetValue + 1][numCoins + 1];
    for (i = 0; i <= numCoins; i++) {
        for (j = 0; j <= targetValue; j++) {
            dpTable[j][i] = 0;
        }
    }

    // Fill in the table using bottom-up approach
    for (i = 1; i <= targetValue; i++) {
        if (coins[0] <= i) {
            dpTable[i][1] = 1;
        }
    }

    for (i = 1; i <= numCoins; i++) {
        for (j = 1; j <= targetValue; j++) {
            if (coins[i - 1] <= j) {
                dpTable[j][i] = dpTable[j][i - 1] + dpTable[j - coins[i - 1]][i - 1];
            }
        }
    }

    // Find the minimum number of coins required
    for (i = numCoins - 1, j = targetValue; i >= 0 && j >= 0; i--, j--) {
        if (dpTable[j][i] > 0) {
            minCoins = i + 1;
            break;
        }
    }

    return minCoins;
}

int main() {
    int coins[] = {1, 5, 10, 25};
    int numCoins = sizeof(coins) / sizeof(coins[0]);
    int targetValue = 63;

    int minCoins = findMinimumCoins(coins, numCoins, targetValue);

    printf("Minimum number of coins required: %d\n", minCoins);

    return 0;
}