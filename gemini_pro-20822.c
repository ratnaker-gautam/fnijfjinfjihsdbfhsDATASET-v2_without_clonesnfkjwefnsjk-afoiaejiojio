//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

// Function to find the minimum number of coins required to make change for a given amount of money
int makeChange(int amount, int coins[], int n)
{
    // Base case: if the amount is 0, no coins are needed
    if (amount == 0)
        return 0;

    // Initialize the minimum number of coins to the maximum possible value
    int minCoins = INT_MAX;

    // Iterate over all the coins
    for (int i = 0; i < n; i++)
    {
        // If the current coin is less than or equal to the amount, then we can use it
        if (coins[i] <= amount)
        {
            // Recursively calculate the minimum number of coins required to make change for the remaining amount
            int subProblemMinCoins = makeChange(amount - coins[i], coins, n);

            // If the subproblem has a valid solution, then update the minimum number of coins
            if (subProblemMinCoins != INT_MAX)
                minCoins = fmin(minCoins, subProblemMinCoins + 1);
        }
    }

    // Return the minimum number of coins
    return minCoins;
}

// Main function to test the makeChange function
int main()
{
    // Initialize the coins and the amount
    int coins[] = {1, 5, 10, 25};
    int n = sizeof(coins) / sizeof(coins[0]);
    int amount = 49;

    // Calculate the minimum number of coins required to make change
    int minCoins = makeChange(amount, coins, n);

    // Print the minimum number of coins
    if (minCoins != INT_MAX)
        printf("Minimum number of coins required: %d\n", minCoins);
    else
        printf("No valid solution\n");

    return 0;
}