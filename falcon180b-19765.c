//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define MAX_COINS 5

int main(void) {
    int n, i, j, max_value, coin_values[MAX_COINS];
    int memo[MAX_COINS][1000];

    // Initialize memo table
    for (i = 0; i < MAX_COINS; i++) {
        for (j = 0; j <= 1000; j++) {
            memo[i][j] = -1;
        }
    }

    // Get number of coins and their values from user
    printf("Enter the number of coins: ");
    scanf("%d", &n);

    printf("Enter the values of the coins:\n");
    for (i = 0; i < n; i++) {
        scanf("%d", &coin_values[i]);
    }

    // Initialize memo table with base cases
    for (i = 0; i < n; i++) {
        memo[i][0] = 0;
    }

    // Compute the maximum number of coins that can be used
    max_value = 0;
    for (i = 0; i < n; i++) {
        if (coin_values[i] > max_value) {
            max_value = coin_values[i];
        }
    }

    // Compute the minimum number of coins needed to make the maximum value
    int min_coins = 0;
    for (i = 0; i < n; i++) {
        if (coin_values[i] <= max_value) {
            if (memo[i][max_value - coin_values[i]] >= 0) {
                memo[i][max_value - coin_values[i]] += 1;
                if (memo[i][max_value - coin_values[i]] < min_coins) {
                    min_coins = memo[i][max_value - coin_values[i]];
                }
            }
        }
    }

    // Print the minimum number of coins needed to make the maximum value
    printf("The minimum number of coins needed to make %d is %d.\n", max_value, min_coins);

    return 0;
}