//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <time.h>

#define MAX_NUM_COINS 1000
#define MAX_NUM_ITEMS 100
#define MAX_VALUE 1000

int main() {
    int num_coins[MAX_NUM_COINS];
    int num_items[MAX_NUM_ITEMS];
    int num_coins_used[MAX_NUM_ITEMS];
    int num_items_used[MAX_NUM_ITEMS];
    int num_items_selected = 0;
    int max_value = 0;
    int total_value = 0;
    int i, j;

    // Initialize random seed
    srand(time(NULL));

    // Generate random number of coins
    for (i = 0; i < MAX_NUM_COINS; i++) {
        num_coins[i] = rand() % MAX_VALUE;
    }

    // Generate random number of items
    for (i = 0; i < MAX_NUM_ITEMS; i++) {
        num_items[i] = rand() % MAX_VALUE;
    }

    // Initialize arrays
    for (i = 0; i < MAX_NUM_ITEMS; i++) {
        num_coins_used[i] = 0;
        num_items_used[i] = 0;
    }

    // Loop through items
    for (i = 0; i < MAX_NUM_ITEMS; i++) {
        // Find minimum number of coins to make up item value
        int min_coins = num_items[i];
        for (j = 0; j < MAX_NUM_COINS; j++) {
            if (num_coins[j] <= min_coins) {
                min_coins = num_coins[j];
            }
        }

        // Check if item can be selected with remaining coins
        if (min_coins <= total_value) {
            total_value += min_coins;
            num_items_selected++;
            num_coins_used[i] = min_coins;
            num_items_used[i] = 1;
        }
    }

    // Print results
    printf("Total value of items: %d\n", total_value);
    printf("Number of items selected: %d\n", num_items_selected);
    printf("Number of coins used: %d\n", total_value);
    printf("Number of items used: %d\n", num_items_selected);
    printf("Items used:\n");
    for (i = 0; i < MAX_NUM_ITEMS; i++) {
        if (num_items_used[i] > 0) {
            printf("%d ", i);
        }
    }
    printf("\n");

    return 0;
}