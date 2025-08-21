//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_COINS 6
#define MAX_VALUES 6

int main() {
    int values[MAX_VALUES] = { 1, 5, 10, 25, 50, 100 };
    int coins[MAX_COINS] = { 1, 5, 10, 25, 50, 100 };
    int num_coins = 0;
    int num_values = 0;
    int i;

    // Generate random number of coins
    srand(time(NULL));
    num_coins = rand() % MAX_COINS + 1;

    // Generate random number of values
    num_values = rand() % MAX_VALUES + 1;

    // Initialize all coins to 0
    for (i = 0; i < num_coins; i++) {
        coins[i] = 0;
    }

    // Initialize all values to 1
    for (i = 0; i < num_values; i++) {
        values[i] = 1;
    }

    // Greedy algorithm for making change
    for (i = num_values - 1; i >= 0; i--) {
        int j;
        for (j = 0; j < num_coins; j++) {
            if (values[i] <= coins[j]) {
                coins[j] += values[i];
                break;
            }
        }
    }

    // Print result
    printf("Number of coins used: ");
    for (i = 0; i < num_coins; i++) {
        printf("%d ", coins[i]);
    }
    printf("\n");

    return 0;
}