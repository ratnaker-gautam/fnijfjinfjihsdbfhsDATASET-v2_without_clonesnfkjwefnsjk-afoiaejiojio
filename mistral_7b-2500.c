//MISTRAL-7B DATASET v1.0 Category: Greedy Algorithms ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>

#define MAX_AMOUNT 10000
#define MIN_COIN 1
#define MAX_COINS 7

typedef struct {
    int value;
    int count;
} Coin;

void printCoins(Coin coins[], int numberOfCoins) {
    printf("Minimum number of coins to make %d:\n", MAX_AMOUNT);
    printf("-----------------------------------\n");
    printf("Coin  | Value  | Quantity\n");
    printf("-----------------------------------\n");
    for (int i = 0; i < numberOfCoins; ++i) {
        printf("%2d       %2d     %5d\n", i + 1, coins[i].value, coins[i].count);
    }
    printf("-----------------------------------\n");
    printf("Total: %d\n", MAX_AMOUNT);
}

int main() {
    int amount = MAX_AMOUNT;
    Coin coins[MAX_COINS];

    coins[0].value = MIN_COIN;
    coins[0].count = 0;

    for (int i = 1; i < MAX_COINS; ++i) {
        coins[i].value = i + MIN_COIN;
        coins[i].count = 0;

        printf("Coin %d: Value = %d\n", i + 1, coins[i].value);
    }

    printf("\n");

    for (int i = 0; i < MAX_COINS; ++i) {
        int numberOfCoins = amount / coins[i].value;
        int remainingAmount = amount % coins[i].value;

        if (remainingAmount > 0) {
            for (int j = 0; j < i; ++j) {
                if (coins[j].value <= remainingAmount) {
                    numberOfCoins += amount / coins[j].value;
                    remainingAmount %= coins[j].value;
                    coins[j].count += numberOfCoins;
                    break;
                }
            }
        }

        if (remainingAmount > 0) {
            coins[i].count += remainingAmount / coins[i].value;
            amount -= (remainingAmount + coins[i].value) * coins[i].count;
        } else {
            coins[i].count += numberOfCoins;
            amount -= numberOfCoins * coins[i].value;
        }
    }

    printCoins(coins, MAX_COINS);

    return EXIT_SUCCESS;
}