//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Function to find the minimum number of coins required to make change
int findMinCoins(int coins[], int n, int amount) {
    int i, minCoins = amount;

    // Initialize the minimum number of coins required to make change
    for (i = 0; i < n; i++) {
        if (coins[i] <= amount) {
            minCoins = amount / coins[i];
        }
    }

    // Return the minimum number of coins required to make change
    return minCoins;
}

// Function to find the maximum subset sum of a given array
int findMaxSubsetSum(int arr[], int n) {
    int i, maxSubsetSum = 0;

    // Initialize the maximum subset sum to the first element of the array
    maxSubsetSum = arr[0];

    // Traverse through the array to find the maximum subset sum
    for (i = 1; i < n; i++) {
        if (arr[i] > maxSubsetSum) {
            maxSubsetSum = arr[i];
        }
    }

    // Return the maximum subset sum
    return maxSubsetSum;
}

int main() {
    int coins[] = {1, 5, 10, 25};
    int amount = 63;
    int minCoins = findMinCoins(coins, 4, amount);
    printf("Minimum number of coins required to make change: %d\n", minCoins);

    int arr[] = {1, 2, 3, 4, 5};
    int n = sizeof(arr) / sizeof(arr[0]);
    int maxSubsetSum = findMaxSubsetSum(arr, n);
    printf("Maximum subset sum of the array: %d\n", maxSubsetSum);

    return 0;
}