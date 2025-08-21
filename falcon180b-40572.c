//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COINS 6

// Function to find the maximum value of a given array
int max_value(int arr[], int n)
{
    int max = arr[0];
    for (int i = 1; i < n; i++)
        if (arr[i] > max)
            max = arr[i];
    return max;
}

// Function to find the maximum number of coins that can be made
int max_coins(int coins[], int n)
{
    int max_val = max_value(coins, n);
    int dp[n + 1][max_val + 1];

    // Initialize the dp table
    for (int i = 0; i <= n; i++)
        for (int j = 0; j <= max_val; j++)
            dp[i][j] = 0;

    // Fill the dp table bottom-up
    for (int i = 0; i <= n; i++)
        dp[i][0] = 1;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= max_val; j++) {
            if (j >= coins[i - 1])
                dp[i][j] = dp[i][j] + dp[i - 1][j - coins[i - 1]];
        }
    }

    // Return the maximum number of coins that can be made
    return dp[n][max_val];
}

int main()
{
    int coins[] = {1, 2, 5, 10, 20, 50};
    int n = sizeof(coins) / sizeof(coins[0]);

    // Find the maximum number of coins that can be made
    int max_coins_made = max_coins(coins, n);

    // Print the result
    printf("The maximum number of coins that can be made is: %d\n", max_coins_made);

    return 0;
}