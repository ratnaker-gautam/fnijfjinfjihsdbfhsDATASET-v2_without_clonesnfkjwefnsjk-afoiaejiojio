//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COINS 100
#define MAX_ITEMS 100

int main() {
    int num_items, num_coins, coin_values[MAX_COINS], item_prices[MAX_ITEMS], i, j;
    char item_names[MAX_ITEMS][20];
    int coin_counts[MAX_COINS] = {0};
    int max_profit = 0;

    // Example data
    num_items = 6;
    num_coins = 4;
    coin_values[0] = 1;
    coin_values[1] = 5;
    coin_values[2] = 10;
    coin_values[3] = 25;
    item_prices[0] = 15;
    item_prices[1] = 20;
    item_prices[2] = 30;
    item_prices[3] = 40;
    item_prices[4] = 50;
    item_prices[5] = 60;
    strcpy(item_names[0], "Item A");
    strcpy(item_names[1], "Item B");
    strcpy(item_names[2], "Item C");
    strcpy(item_names[3], "Item D");
    strcpy(item_names[4], "Item E");
    strcpy(item_names[5], "Item F");

    int max_items = 0;
    for (i = 0; i < num_items; i++) {
        if (item_prices[i] > max_profit) {
            max_profit = item_prices[i];
            max_items = 1;
        } else if (item_prices[i] == max_profit) {
            max_items++;
        }
    }

    if (max_items == num_items) {
        printf("All items have the same highest profit value: %d\n", max_profit);
    } else {
        printf("The highest profit item is: %s\n", item_names[0]);
    }

    return 0;
}