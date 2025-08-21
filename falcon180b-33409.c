//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COINS 1000
#define MAX_VALUES 1000

typedef struct {
    int value;
    int count;
} Coin;

typedef struct {
    Coin coins[MAX_COINS];
    int num_coins;
} CoinSet;

void init_coins(CoinSet *set) {
    memset(set->coins, 0, sizeof(Coin) * MAX_COINS);
    set->num_coins = 0;
}

void add_coin(CoinSet *set, int value, int count) {
    if (set->num_coins >= MAX_COINS) {
        printf("Error: Too many coins!\n");
        exit(1);
    }
    Coin coin;
    coin.value = value;
    coin.count = count;
    set->coins[set->num_coins++] = coin;
}

int greedy_algorithm(int total_value, CoinSet *set) {
    int num_coins = 0;
    int value = total_value;
    while (value > 0) {
        int i;
        for (i = 0; i < set->num_coins; i++) {
            if (set->coins[i].value <= value) {
                value -= set->coins[i].value;
                num_coins++;
                break;
            }
        }
        if (i == set->num_coins) {
            printf("Error: Cannot make change!\n");
            exit(1);
        }
    }
    return num_coins;
}

int main() {
    CoinSet set;
    init_coins(&set);
    add_coin(&set, 1, 100);
    add_coin(&set, 5, 50);
    add_coin(&set, 10, 25);
    add_coin(&set, 25, 20);
    int total_value = 63;
    int num_coins = greedy_algorithm(total_value, &set);
    printf("Minimum number of coins: %d\n", num_coins);
    return 0;
}