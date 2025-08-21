//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_COINS 5

int main() {
    int numCoins[MAX_COINS] = {1, 5, 10, 25, 50};
    int numCoinsLeft[MAX_COINS];
    int numCoinsUsed = 0;
    int numCoinsTotal = 0;
    int numCoinsRemaining = 0;
    int i;

    // Initialize the number of coins left for each denomination
    for (i = 0; i < MAX_COINS; i++) {
        numCoinsLeft[i] = numCoins[i];
    }

    // Get the total amount of money to be paid
    int total = rand() % 100;

    // Initialize the number of coins used to 0
    numCoinsUsed = 0;

    // Initialize the number of coins remaining to the total amount
    numCoinsRemaining = total;

    // Initialize the number of coins total to 0
    numCoinsTotal = 0;

    // Continue until the total amount has been paid
    while (numCoinsRemaining > 0) {
        // Find the smallest coin that can be used
        int minCoin = numCoins[0];
        for (i = 1; i < MAX_COINS; i++) {
            if (numCoinsLeft[i] > 0 && numCoins[i] < minCoin) {
                minCoin = numCoins[i];
            }
        }

        // Subtract the smallest coin from the total amount
        numCoinsRemaining -= minCoin;

        // Subtract the smallest coin from the coins remaining for that denomination
        numCoinsLeft[minCoin - 1]--;

        // Add the smallest coin to the total number of coins used
        numCoinsTotal += minCoin;

        // Add the smallest coin to the number of coins used
        numCoinsUsed++;
    }

    // Print the results
    printf("Total amount: $%d\n", total);
    printf("Number of coins used: %d\n", numCoinsUsed);
    printf("Coins used: ");
    for (i = 0; i < MAX_COINS; i++) {
        if (numCoinsLeft[i] == 0) {
            printf("%d ", numCoins[i]);
        }
    }
    printf("\n");

    return 0;
}