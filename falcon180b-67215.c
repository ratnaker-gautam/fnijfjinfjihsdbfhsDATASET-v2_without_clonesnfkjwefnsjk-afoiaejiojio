//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>

#define MAX_COINS 6
#define MAX_ITEMS 4

int main() {
    int num_items;
    int num_coins[MAX_COINS];
    int num_items_selected = 0;
    int num_coins_selected = 0;
    int i, j;

    // Generate random number of items
    num_items = rand() % MAX_ITEMS + 1;

    // Generate random coin values
    for (i = 0; i < MAX_COINS; i++) {
        num_coins[i] = rand() % 10 + 1;
    }

    // Sort coin values in descending order
    for (i = 0; i < MAX_COINS - 1; i++) {
        for (j = i + 1; j < MAX_COINS; j++) {
            if (num_coins[i] < num_coins[j]) {
                int temp = num_coins[i];
                num_coins[i] = num_coins[j];
                num_coins[j] = temp;
            }
        }
    }

    // Initialize variables
    for (i = 0; i < MAX_COINS; i++) {
        num_coins_selected += num_coins[i];
    }

    // Generate random item prices
    int prices[MAX_ITEMS];
    for (i = 0; i < num_items; i++) {
        prices[i] = rand() % num_coins_selected + 1;
    }

    // Sort item prices in descending order
    for (i = 0; i < num_items - 1; i++) {
        for (j = i + 1; j < num_items; j++) {
            if (prices[i] < prices[j]) {
                int temp = prices[i];
                prices[i] = prices[j];
                prices[j] = temp;
            }
        }
    }

    // Initialize variables
    for (i = 0; i < num_items; i++) {
        num_items_selected += prices[i];
    }

    // Check if all items can be selected
    if (num_items_selected > num_coins_selected) {
        printf("Not all items can be selected.\n");
    } else {
        printf("All items can be selected.\n");
    }

    return 0;
}