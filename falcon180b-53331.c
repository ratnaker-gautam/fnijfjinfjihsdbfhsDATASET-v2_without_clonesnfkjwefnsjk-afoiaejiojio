//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COINS 6
#define MAX_ITEMS 5

// Function to find the maximum value of a subarray of coins with given size
int max_value(int coins[], int n) {
    int max_value = coins[0];
    int i;
    for (i = 1; i < n; i++) {
        if (coins[i] > max_value) {
            max_value = coins[i];
        }
    }
    return max_value;
}

// Function to find the minimum number of coins needed to make change
int min_coins(int coins[], int n, int value) {
    int i;
    for (i = 0; i < n; i++) {
        if (value >= coins[i]) {
            return i + 1;
        }
    }
    return -1;
}

// Function to find the maximum value of items that can be bought with given coins
int max_value_items(int coins[], int n, int items[], int m) {
    int i, j;
    int max_value = 0;
    for (i = 0; i < m; i++) {
        int item_value = items[i];
        int coin_index = min_coins(coins, n, item_value);
        if (coin_index!= -1) {
            max_value += item_value;
            for (j = 0; j < coin_index; j++) {
                coins[j] -= item_value;
            }
        }
    }
    return max_value;
}

int main() {
    int coins[] = { 1, 5, 10, 25, 50, 100 };
    int items[] = { 10, 20, 30, 40, 50 };
    int n = sizeof(coins) / sizeof(coins[0]);
    int m = sizeof(items) / sizeof(items[0]);
    int i, j;

    // Find the maximum value of items that can be bought with given coins
    int max_value_items_result = max_value_items(coins, n, items, m);

    // Print the result
    printf("The maximum value of items that can be bought with given coins is %d\n", max_value_items_result);

    return 0;
}