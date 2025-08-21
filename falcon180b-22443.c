//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: visionary
#include <stdio.h>
#include <stdlib.h>

#define MAX_NUM 10
#define MAX_COINS 6

int coins[MAX_COINS] = {1, 5, 10, 25, 50, 100};
int numCoins = 0;
int num = 0;
int i, j;

void init() {
    num = 0;
    numCoins = 0;
    for (i = 0; i < MAX_COINS; i++) {
        coins[i] = 1;
    }
}

void getNum(int n) {
    num = n;
}

int getNumCoins() {
    return numCoins;
}

void addCoin(int coin) {
    if (coin > 0 && coin <= 100) {
        coins[numCoins] = coin;
        numCoins++;
    }
}

void greedyAlgorithm() {
    int minDiff = 100;
    int minIndex = 0;
    for (i = 0; i < numCoins; i++) {
        if (coins[i] <= num) {
            int diff = num - coins[i];
            if (diff < minDiff) {
                minDiff = diff;
                minIndex = i;
            }
        }
    }
    numCoins--;
    num -= coins[minIndex];
    for (j = minIndex; j < numCoins; j++) {
        coins[j] = coins[j + 1];
    }
    coins[numCoins] = 0;
}

int main() {
    init();
    getNum(63);
    int i;
    for (i = 1; i <= 100; i++) {
        addCoin(i);
        greedyAlgorithm();
        printf("Number of coins used: %d\n", numCoins);
    }
    return 0;
}