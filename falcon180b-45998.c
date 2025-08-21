//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 20

// Function to print the coins used for a given amount
void printCoins(int amount, int coins[MAX_NUM]) {
    int i;
    for (i = 0; i < MAX_NUM; i++) {
        if (amount - coins[i] >= 0) {
            printf("%d ", coins[i]);
            amount -= coins[i];
        }
    }
}

int main() {
    int amount, i, j, k;
    int coins[MAX_NUM];
    int minCoins[MAX_NUM];
    int n;

    // Initialize the coins array
    for (i = 0; i < MAX_NUM; i++) {
        coins[i] = -1;
    }

    // Initialize the minCoins array
    for (i = 0; i < MAX_NUM; i++) {
        minCoins[i] = i;
    }

    // Get the amount of money from the user
    printf("Enter the amount of money: ");
    scanf("%d", &amount);

    // Initialize the coins array
    for (i = 0; i < MAX_NUM; i++) {
        if (amount >= i) {
            coins[i] = i;
        }
    }

    // Initialize the minCoins array
    for (i = 0; i < MAX_NUM; i++) {
        if (amount >= i) {
            minCoins[i] = i;
        }
    }

    // Initialize the number of coins
    n = 0;

    // Fill in the minCoins array
    for (i = 0; i < MAX_NUM; i++) {
        if (coins[i]!= -1) {
            for (j = 0; j < i; j++) {
                if (coins[j]!= -1 && minCoins[i] > minCoins[j] + coins[i]) {
                    minCoins[i] = minCoins[j] + coins[i];
                }
            }
            n += minCoins[i];
        }
    }

    // Print the coins used
    printf("Coins used: ");
    for (i = 0; i < MAX_NUM; i++) {
        if (coins[i]!= -1) {
            printf("%d ", coins[i]);
        }
    }

    printf("\nMinimum coins required: %d\n", n);

    return 0;
}