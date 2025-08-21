//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>
#include <string.h>

#define MAX_COINS 6
#define MAX_VALUE 1000

typedef struct {
    int value;
    char name[10];
} Coin;

void generateCoins(Coin coins[], int n) {
    for (int i = 0; i < n; i++) {
        coins[i].value = rand() % MAX_VALUE + 1;
        sprintf(coins[i].name, "Coin %d", i + 1);
    }
}

int compareCoins(const void *a, const void *b) {
    Coin coinA = *(Coin *)a;
    Coin coinB = *(Coin *)b;

    if (coinA.value > coinB.value)
        return -1;
    else if (coinA.value < coinB.value)
        return 1;
    else
        return 0;
}

int main() {
    srand(time(NULL));

    Coin coins[MAX_COINS];
    int n = rand() % MAX_COINS + 1;
    generateCoins(coins, n);

    qsort(coins, n, sizeof(Coin), compareCoins);

    int maxValue = 0;
    for (int i = 0; i < n; i++) {
        printf("%s: %d\n", coins[i].name, coins[i].value);
        if (coins[i].value > maxValue)
            maxValue = coins[i].value;
    }

    int targetValue = rand() % maxValue + 1;
    printf("\nTarget value: %d\n", targetValue);

    int count = 0;
    for (int i = 0; i < n; i++) {
        if (coins[i].value <= targetValue) {
            count++;
            targetValue -= coins[i].value;
        }
    }

    printf("\nMinimum number of coins: %d\n", count);

    return 0;
}