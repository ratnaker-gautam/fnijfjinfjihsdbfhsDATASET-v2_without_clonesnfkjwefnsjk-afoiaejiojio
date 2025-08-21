//Falcon2-11B DATASET v1.0 Category: Greedy Algorithms ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Greedy algorithm to solve the knapsack problem
int knapsack(int capacity, int items[], int n) {
    int i, j, weight, value;
    int dp[n+1][capacity+1];
    
    // Initialize the DP array
    for (i = 0; i <= n; i++) {
        for (j = 0; j <= capacity; j++) {
            if (i == 0 || j == 0) {
                dp[i][j] = 0;
            } else {
                dp[i][j] = 0;
            }
        }
    }
    
    for (i = 1; i <= n; i++) {
        for (j = 1; j <= capacity; j++) {
            if (items[i - 1] <= j) {
                dp[i][j] = dp[i - 1][j - items[i - 1]] + items[i - 1] * dp[i - 1][j];
            } else {
                dp[i][j] = dp[i - 1][j];
            }
        }
    }
    
    return dp[n][capacity];
}

int main() {
    int capacity, items[10], n, value;
    int i;
    
    // Generate random items
    srand(time(NULL));
    for (i = 0; i < 10; i++) {
        items[i] = rand() % 100;
    }
    
    // Generate random capacity
    capacity = rand() % 100;
    
    // Solve the knapsack problem
    value = knapsack(capacity, items, 10);
    
    // Print the result
    printf("Maximum value: %d\n", value);
    
    return 0;
}