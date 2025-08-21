//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: automated
#include <stdio.h>
#include <stdlib.h>

#define MAX_COINS 100

int coins[MAX_COINS];
int num_coins;

void init() {
    int i;
    for (i = 0; i < MAX_COINS; i++) {
        coins[i] = 0;
    }
    num_coins = 0;
}

void add_coin(int value) {
    if (num_coins >= MAX_COINS) {
        printf("Error: too many coins\n");
        exit(1);
    }
    coins[num_coins] = value;
    num_coins++;
}

int get_smallest_coin(int amount) {
    int smallest_coin = MAX_COINS;
    int i;
    for (i = 0; i < num_coins; i++) {
        if (coins[i] <= amount) {
            smallest_coin = coins[i];
        }
    }
    return smallest_coin;
}

int main() {
    int i;
    int amount;
    init();
    printf("Enter the number of coins: ");
    scanf("%d", &num_coins);
    printf("Enter the values of the coins:\n");
    for (i = 0; i < num_coins; i++) {
        scanf("%d", &coins[i]);
    }
    printf("Enter the amount to be paid: ");
    scanf("%d", &amount);
    int smallest_coin = get_smallest_coin(amount);
    printf("The smallest coin needed is %d\n", smallest_coin);
    int j = 0;
    while (amount > 0) {
        if (coins[j] == smallest_coin) {
            amount -= smallest_coin;
            j = 0;
        } else if (coins[j] < smallest_coin) {
            j++;
        } else {
            amount -= smallest_coin;
        }
    }
    printf("The number of coins used is %d\n", j + 1);
    return 0;
}