//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 1000

int main() {
    int n, i, j;
    int coins[] = {1, 5, 10, 25};
    int dp[MAX_SIZE][MAX_SIZE];
    int max_value;
    int index;

    // Initialize the dynamic programming table
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            dp[i][j] = 0;
        }
    }

    // Get the number of coins and the amount to be changed
    scanf("%d", &n);
    scanf("%d", &max_value);

    // Initialize the first row of the dynamic programming table
    for (i = 0; i <= n; i++) {
        dp[0][i] = 1;
    }

    // Fill the dynamic programming table
    for (i = 1; i <= n; i++) {
        for (j = 0; j <= max_value; j++) {
            if (j >= coins[0]) {
                dp[i][j] += dp[i-1][j-coins[0]];
            }
            if (j >= coins[1]) {
                dp[i][j] += dp[i-1][j-coins[1]];
            }
            if (j >= coins[2]) {
                dp[i][j] += dp[i-1][j-coins[2]];
            }
            if (j >= coins[3]) {
                dp[i][j] += dp[i-1][j-coins[3]];
            }
        }
    }

    // Find the minimum number of coins required to make the given amount
    index = n;
    while (index >= 0 && dp[n][max_value] == 0) {
        index--;
    }

    // Print the result
    printf("The minimum number of coins required to make %d is %d.\n", max_value, index);

    return 0;
}