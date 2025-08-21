//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>

// Function to find the minimum coins required to make a given amount
int min_coins(int coins[], int n, int amount) {
    int i, min = amount;

    // Initialize the minimum coins required for each denomination
    for (i = 0; i < n; i++) {
        if (coins[i] <= amount) {
            min = min - coins[i];
        }
    }

    // Return the minimum coins required
    return min;
}

// Function to implement the greedy algorithm for coin change problem
void coin_change(int coins[], int n, int amount) {
    int i, j, k;

    // Initialize the minimum coins required for each denomination
    int min = min_coins(coins, n, amount);

    // Print the minimum coins required
    printf("Minimum coins required: %d\n", min);

    // Print the coin denominations used to make the minimum coins
    printf("Coin denominations used: ");
    for (i = 0; i < n; i++) {
        if (coins[i] <= amount) {
            for (j = 0; j < min; j++) {
                printf("%d ", coins[i]);
            }
        }
    }
    printf("\n");
}

// Driver program to test the coin_change function
int main() {
    int coins[] = { 1, 5, 10, 25 };
    int n = sizeof(coins) / sizeof(coins[0]);
    int amount = 63;

    // Call the coin_change function
    coin_change(coins, n, amount);

    return 0;
}