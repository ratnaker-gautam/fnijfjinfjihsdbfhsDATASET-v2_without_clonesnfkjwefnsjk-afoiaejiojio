//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_COINS 6
#define MAX_VALUES 100

// Function to find the minimum number of coins required to make a given amount
int min_coins(int values[], int n, int amount) {
    int coins[MAX_COINS] = {1, 5, 10, 25, 50, 100};
    int min_coins = MAX_COINS;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < MAX_COINS; j++) {
            if (values[i] >= coins[j]) {
                int remaining_amount = amount - values[i];
                int coins_used = 0;

                while (coins[j] <= remaining_amount) {
                    coins_used++;
                    remaining_amount -= coins[j];
                }

                if (remaining_amount == 0) {
                    if (coins_used < min_coins) {
                        min_coins = coins_used;
                    }
                }
            }
        }
    }

    return min_coins;
}

int main() {
    srand(time(NULL));

    int values[MAX_VALUES];
    int n = rand() % MAX_VALUES + 1; // Random number of values between 1 and 100

    for (int i = 0; i < n; i++) {
        values[i] = rand() % 100 + 1; // Random values between 1 and 100
    }

    int amount = rand() % 200 + 1; // Random amount between 1 and 200

    int min_coins_required = min_coins(values, n, amount);

    printf("Minimum coins required to make %d: %d\n", amount, min_coins_required);

    return 0;
}