//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COINS 1000
#define MAX_AMOUNT 1000000

int coins[MAX_COINS];
int amount;
int nCoins;

void init() {
    int i;
    for (i = 0; i < MAX_COINS; i++) {
        coins[i] = i + 1;
    }
    amount = 0;
    nCoins = 0;
}

void getCoins(int *coins, int n) {
    int i;
    for (i = 0; i < n; i++) {
        scanf("%d", &coins[i]);
    }
}

int getMinCoins(int amount) {
    int i;
    for (i = MAX_COINS - 1; i >= 0; i--) {
        if (coins[i] <= amount) {
            return i + 1;
        }
    }
    return 0;
}

void getResult(int *coins, int n) {
    int i;
    for (i = 0; i < n; i++) {
        printf("%d ", coins[i]);
    }
    printf("\n");
}

int main() {
    init();
    int n;
    printf("Enter the number of coins: ");
    scanf("%d", &n);
    int *coins = (int *)malloc(n * sizeof(int));
    getCoins(coins, n);
    int minCoins = getMinCoins(amount);
    printf("Minimum coins required: %d\n", minCoins);
    if (minCoins == 0) {
        printf("No coins found.\n");
        return 0;
    }
    int i;
    for (i = 0; i < n; i++) {
        if (coins[i] == minCoins) {
            printf("Coins used: %d\n", coins[i]);
            getResult(coins, n);
            return 0;
        }
    }
    printf("No coins found.\n");
    return 0;
}