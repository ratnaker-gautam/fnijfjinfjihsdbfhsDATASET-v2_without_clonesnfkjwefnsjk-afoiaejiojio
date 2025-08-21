//MISTRAL-7B DATASET v1.0 Category: Greedy Algorithms ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#define MAX_AMOUNT 1000
#define NUM_COINS 6
typedef struct {
    int value;
    int count;
} Coin;

int coinChange(int amount, Coin coins[]) {
    int minCoins = amount;

    for (int i = 0; i < NUM_COINS; i++) {
        while (amount >= coins[i].value) {
            amount -= coins[i].value;
            coins[i].count++;
            minCoins -= coins[i].value;
        }
    }

    return minCoins;
}

int coinSetCompleteness(Coin coins[], int numCoins) {
    int set[MAX_AMOUNT + 1];

    for (int i = 0; i < numCoins; i++)
        set[coins[i].value] = 1;

    for (int i = 1; i <= MAX_AMOUNT; i++)
        if (!set[i])
            return 0;

    return 1;
}

void printCoins(int amount, Coin coins[]) {
    printf("Coins used to make %d cents:\n", amount);
    for (int i = 0; i < NUM_COINS; i++) {
        while (coins[i].count > 0) {
            printf("%d coin%s ", coins[i].value, coins[i].count > 1 ? "s" : "");
            coins[i].count--;
            amount -= coins[i].value;
            if (amount == 0)
                break;
        }
    }
}

int main() {
    Coin coins[NUM_COINS] = {{1, 0}, {5, 0}, {10, 0}, {25, 0}, {50, 0}, {100, 0}};

    int amount = 123;

    if (coinSetCompleteness(coins, NUM_COINS)) {
        int change = coinChange(amount, coins);
        printf("Minimum number of coins needed: %d\n", change);
        printCoins(amount, coins);
    } else {
        printf("The coin denominations set is not coin set completeness.\n");
    }

    return 0;
}