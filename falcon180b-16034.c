//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: scalable
#include <stdio.h>
#include <stdlib.h>

#define MAX_NUM_COINS 1000

typedef struct {
    int value;
    int numCoins;
} Coin;

Coin coins[MAX_NUM_COINS];
int numCoins = 0;

void init() {
    for (int i = 0; i < MAX_NUM_COINS; i++) {
        coins[i].value = -1;
        coins[i].numCoins = 0;
    }
    numCoins = 0;
}

int getNumCoins(int amount, int index) {
    if (index == numCoins) {
        return -1;
    }
    if (coins[index].value == amount) {
        return coins[index].numCoins;
    }
    if (coins[index].value > amount) {
        return -1;
    }
    int numCoins = 0;
    for (int i = index; i < numCoins; i++) {
        if (coins[i].value == amount) {
            return coins[i].numCoins;
        }
        if (coins[i].value > amount) {
            break;
        }
        numCoins++;
    }
    return -1;
}

void makeChange(int amount) {
    int numCoins = getNumCoins(amount, 0);
    if (numCoins == -1) {
        printf("No coins available for %d\n", amount);
        return;
    }
    printf("Minimum coins: %d\n", numCoins);
}

int main() {
    init();
    for (int i = 0; i < MAX_NUM_COINS; i++) {
        int value = rand() % 100;
        int numCoins = rand() % 10;
        coins[i].value = value;
        coins[i].numCoins = numCoins;
        numCoins++;
    }
    int amount;
    printf("Enter an amount: ");
    scanf("%d", &amount);
    makeChange(amount);
    return 0;
}