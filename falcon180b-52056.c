//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

#define MAX_COINS 100
#define MAX_AMOUNT 1000

void print_array(int arr[], int n) {
    printf("Array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int coins[] = {1, 5, 10, 25};
    int amount = 63;
    int n = sizeof(coins) / sizeof(coins[0]);
    int dp[n + 1][MAX_AMOUNT + 1];

    // Initialize the dp table
    for (int i = 0; i <= n; i++) {
        for (int j = 0; j <= MAX_AMOUNT; j++) {
            dp[i][j] = 0;
        }
    }

    // Fill the dp table
    for (int i = 0; i <= n; i++) {
        dp[i][0] = 1;
    }

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= MAX_AMOUNT; j++) {
            if (j >= coins[i - 1]) {
                dp[i][j] = dp[i][j - coins[i - 1]] + dp[i - 1][j];
            }
        }
    }

    // Print the dp table
    printf("DP Table:\n");
    for (int i = 0; i <= n; i++) {
        for (int j = 0; j <= MAX_AMOUNT; j++) {
            printf("%d ", dp[i][j]);
        }
        printf("\n");
    }

    // Find the minimum number of coins
    int min_coins = dp[n][amount];
    printf("\nMinimum number of coins required: %d\n", min_coins);

    return 0;
}