//MISTRAL-7B DATASET v1.0 Category: Greedy Algorithms ; Style: detailed
#include <stdio.h>
#include <stdlib.h>

#define MAX_COINS 100

// Structure to represent a coin
typedef struct {
    int value;
    int count;
} Coin;

// Comparator function for qsort to sort coins in descending order
void coinSort(Coin coins[], int low, int high) {
    if (low < high) {
        int i = low, j = high;
        Coin temp;
        while (i < j) {
            while (i < j && coins[i].value >= coins[j].value) j--;
            if (i < j) {
                temp = coins[i];
                coins[i] = coins[j];
                coins[j] = temp;
            }
            while (i < j && coins[j].value >= coins[i].value) i++;
            if (i < j) {
                temp = coins[i];
                coins[i] = coins[j];
                coins[j] = temp;
            }
        }
        coins[i] = coins[high];
        coins[high] = temp;
    }
}

// Function to find minimum number of coins to make a given amount
int coinChange(Coin coins[], int amount, int numCoins) {
    int minCoins = amount / coins[0].value;

    if (amount % coins[0].value == 0)
        return minCoins;

    // Sort coins in descending order
    coinSort(coins, 0, numCoins - 1);

    int i = 0, count = 0;
    while (amount > 0 && i < numCoins) {
        // Use the largest coin that doesn't exceed the remaining amount
        int coinsUsed = coins[i].value;
        count += amount / coinsUsed;
        amount = amount % coinsUsed;
        coins[i].count += count;
        i++;
    }

    for (int j = 0; j < numCoins; j++) {
        if (coins[j].count > 0)
            printf("Coin %d: %d\n", coins[j].value, coins[j].count);
    }

    return count;
}

// Driver code
int main() {
    Coin coins[MAX_COINS] = {0};
    int amount = 25;
    int numCoins = 6;

    // Initialize coins with their values
    coins[0].value = 1;
    coins[1].value = 5;
    coins[2].value = 10;
    coins[3].value = 25;
    coins[4].value = 50;
    coins[5].value = 100;

    // Call the coinChange function
    int result = coinChange(coins, amount, numCoins);

    printf("Minimum number of coins to make %d: %d\n", amount, result);

    return 0;
}