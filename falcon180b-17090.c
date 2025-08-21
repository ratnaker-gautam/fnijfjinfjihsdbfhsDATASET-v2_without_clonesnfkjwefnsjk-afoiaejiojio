//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100
#define MAX_COINS 6

int greedy_solution(int amount, int coins[], int n) {
    int i;
    for (i = 0; i < n; i++) {
        if (amount >= coins[i]) {
            amount -= coins[i];
        }
    }
    return amount;
}

int main() {
    int amount, num_coins, i;
    int coins[MAX_COINS];

    // initialize random seed
    srand(time(NULL));

    // generate random amount
    amount = rand() % MAX_NUM + 1;

    // generate random number of coins
    num_coins = rand() % MAX_COINS + 1;

    // generate random coins
    for (i = 0; i < num_coins; i++) {
        coins[i] = rand() % MAX_NUM + 1;
    }

    // sort the coins in descending order
    for (i = 0; i < num_coins - 1; i++) {
        for (int j = i + 1; j < num_coins; j++) {
            if (coins[i] < coins[j]) {
                int temp = coins[i];
                coins[i] = coins[j];
                coins[j] = temp;
            }
        }
    }

    // print the initial amount
    printf("The amount is: %d\n", amount);

    // print the coins
    printf("The coins are: ");
    for (i = 0; i < num_coins; i++) {
        printf("%d ", coins[i]);
    }
    printf("\n");

    // print the greedy solution
    printf("The minimum number of coins required to make the amount is: %d\n", greedy_solution(amount, coins, num_coins));

    return 0;
}