//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>

#define MAX_COINS 6
#define MAX_VALUE 10000

int main() {
    int coins[] = {1, 5, 10, 25};
    int values[] = {1, 5, 10, 25};
    int n = sizeof(coins) / sizeof(coins[0]);
    int max_value = MAX_VALUE;
    int dp[n+1][max_value+1];

    // Initialize the DP table
    for(int i=0; i<=n; i++) {
        for(int j=0; j<=max_value; j++) {
            dp[i][j] = 0;
        }
    }

    // Build the DP table
    for(int i=0; i<=n; i++) {
        dp[i][0] = 1;
    }

    for(int i=1; i<=n; i++) {
        for(int j=1; j<=max_value; j++) {
            int k = 0;
            while(j >= coins[k]) {
                if(dp[i-1][j-coins[k]] > 0) {
                    dp[i][j] = 1;
                    break;
                }
                k++;
            }
        }
    }

    // Print the solution
    int num_coins = 0;
    int total_value = 0;
    for(int j=max_value; j>=1; j--) {
        if(dp[n][j] > 0) {
            total_value += j;
            num_coins++;
        }
    }

    printf("Total value: %d\n", total_value);
    printf("Number of coins: %d\n", num_coins);

    return 0;
}