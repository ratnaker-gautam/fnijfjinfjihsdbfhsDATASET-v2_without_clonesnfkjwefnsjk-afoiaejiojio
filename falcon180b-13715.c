//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COINS 5

typedef struct {
    int value;
    char name[10];
} Coin;

void generateCoins(Coin coins[], int numCoins) {
    for (int i = 0; i < numCoins; i++) {
        sprintf(coins[i].name, "Coin %d", i + 1);
        coins[i].value = rand() % 100 + 1;
    }
}

int main() {
    Coin coins[MAX_COINS];
    int numCoins;

    // Generate random coins
    generateCoins(coins, MAX_COINS);

    // Sort coins in descending order of value
    for (int i = 0; i < MAX_COINS - 1; i++) {
        for (int j = i + 1; j < MAX_COINS; j++) {
            if (coins[i].value < coins[j].value) {
                Coin temp = coins[i];
                coins[i] = coins[j];
                coins[j] = temp;
            }
        }
    }

    // Greedily select coins to make change
    int total = 0;
    for (int i = 0; i < MAX_COINS; i++) {
        if (coins[i].value <= total + 1) {
            total += coins[i].value;
        } else {
            break;
        }
    }

    printf("Total value of coins: %d\n", total);

    return 0;
}