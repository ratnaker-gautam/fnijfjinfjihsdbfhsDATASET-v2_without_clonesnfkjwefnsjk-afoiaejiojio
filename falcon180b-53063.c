//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

#define MAX_COINS 7
#define MAX_VAL 1000

// Function to find the maximum value using greedy algorithm
void findMaxValue(int coins[], int n, int val) {
    // Initialize the value of each coin
    int coinVal[MAX_COINS] = {1, 5, 10, 25, 50, 100, 500};

    // Initialize the value of the current combination
    int currVal = 0;

    // Initialize the number of coins in the current combination
    int currCoins = 0;

    // Initialize the maximum value found so far
    int maxVal = 0;

    // Initialize the number of coins in the maximum value found so far
    int maxCoins = 0;

    // Initialize the index of the last coin used in the current combination
    int lastCoin = 0;

    // Loop through each coin
    for (int i = 0; i < n; i++) {
        // If the value of the current coin is less than the maximum value
        if (coins[i] <= val) {
            // Add the value of the current coin to the current combination
            currVal += coins[i];
            // Increment the number of coins in the current combination
            currCoins++;
            // Update the last coin used in the current combination
            lastCoin = i;
        } else {
            // If the value of the current coin is greater than the maximum value
            if (currVal > maxVal) {
                // Update the maximum value found so far
                maxVal = currVal;
                // Update the number of coins in the maximum value found so far
                maxCoins = currCoins;
            }
            // Reset the current combination
            currVal = 0;
            currCoins = 0;
            // Update the last coin used in the current combination
            lastCoin = i - 1;
        }
    }

    // Print the maximum value found
    printf("Maximum value: $%d\n", maxVal);

    // Print the number of coins used to obtain the maximum value
    printf("Number of coins: %d\n", maxCoins);

    // Print the last coin used in the maximum value combination
    printf("Last coin used: $%d\n", coins[lastCoin]);
}

// Main function
int main() {
    // Initialize the array of coins
    int coins[] = {1, 5, 10, 25, 50, 100, 500};

    // Initialize the value to find the maximum value for
    int val = 500;

    // Call the function to find the maximum value
    findMaxValue(coins, 7, val);

    return 0;
}