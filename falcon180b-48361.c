//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

// Function to find the maximum suffix of a string which is also a prefix
int findMaxSuffix(char *str) {
    int i = strlen(str) - 1;
    int j = 0;
    while (i >= 0 && str[i] == str[j]) {
        i--;
        j++;
    }
    return j;
}

// Function to find the longest common suffix of two strings
int findLongestCommonSuffix(char *str1, char *str2) {
    int i = strlen(str1) - 1;
    int j = strlen(str2) - 1;
    int k = 0;
    while (i >= 0 && j >= 0 && str1[i] == str2[j]) {
        i--;
        j--;
        k++;
    }
    return k;
}

// Function to implement the greedy algorithm for the change-making problem
int findMinimumCoins(int coins[], int n, int amount) {
    int i = 0;
    while (i < n && coins[i] <= amount) {
        amount -= coins[i];
        i++;
    }
    if (amount == 0) {
        return i;
    } else {
        return -1;
    }
}

// Function to implement the greedy algorithm for the fractional knapsack problem
void fractionalKnapsack(int W, int wt[], int val[], int n) {
    int i = 0;
    int currVal = 0;
    while (currVal < W && i < n) {
        if (wt[i] <= W) {
            currVal += val[i];
            W -= wt[i];
        }
        i++;
    }
    printf("Maximum value that can be obtained: %d\n", currVal);
}

int main() {
    // Example code for the change-making problem
    int coins[] = {1, 5, 10, 25};
    int amount = 63;
    int res = findMinimumCoins(coins, 4, amount);
    if (res!= -1) {
        printf("Minimum number of coins required: %d\n", res);
    } else {
        printf("Amount cannot be made using given coins\n");
    }

    // Example code for the fractional knapsack problem
    int val[] = {60, 100, 120};
    int wt[] = {10, 20, 30};
    int W = 50;
    fractionalKnapsack(W, wt, val, 3);

    return 0;
}