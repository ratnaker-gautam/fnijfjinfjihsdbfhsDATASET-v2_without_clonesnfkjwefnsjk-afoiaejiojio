//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: invasive
#include <stdio.h>
#include <stdlib.h>

#define MAX_NUM_COINS 100
#define MAX_VALUE 1000

typedef struct {
    int value;
    int index;
} coin;

coin coins[MAX_NUM_COINS];

void init_coins() {
    int i;
    for (i = 0; i < MAX_NUM_COINS; i++) {
        coins[i].value = i + 1;
        coins[i].index = i;
    }
}

int get_coin_value(int index) {
    return coins[index].value;
}

int get_num_coins() {
    return MAX_NUM_COINS;
}

void print_coins() {
    int i;
    for (i = 0; i < MAX_NUM_COINS; i++) {
        printf("%d: %d\n", i, coins[i].value);
    }
}

int main() {
    int target_value, num_coins, i;

    init_coins();

    printf("Enter the target value: ");
    scanf("%d", &target_value);

    num_coins = 0;

    while (target_value > 0) {
        int max_value = 0;
        int max_index = -1;

        for (i = 0; i < MAX_NUM_COINS; i++) {
            if (coins[i].value <= target_value) {
                if (coins[i].value > max_value) {
                    max_value = coins[i].value;
                    max_index = i;
                }
            }
        }

        if (max_index == -1) {
            printf("No coins available.\n");
            break;
        }

        target_value -= max_value;
        num_coins++;

        printf("Using coin with value %d.\n", max_value);
    }

    printf("Number of coins used: %d\n", num_coins);

    return 0;
}