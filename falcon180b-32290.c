//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_COINS 6
#define MAX_VALUE 100

int main() {
    int num_coins[MAX_NUM_COINS];
    int value[MAX_NUM_COINS] = {1, 5, 10, 25, 50, 100};
    int num_coins_used = 0;
    int total_value = 0;
    int i, j, min_value_index;

    // Initialize random seed
    srand(time(NULL));

    // Generate random value
    int random_value = rand() % MAX_VALUE + 1;

    // Print the random value
    printf("Random value: %d\n", random_value);

    // Initialize num_coins array with 0
    for (i = 0; i < MAX_NUM_COINS; i++) {
        num_coins[i] = 0;
    }

    // Find the minimum number of coins required to make the random value
    for (i = 0; i < MAX_NUM_COINS; i++) {
        if (value[i] <= random_value) {
            num_coins[i] = (random_value / value[i]) + ((random_value % value[i])? 1 : 0);
            if (num_coins_used == 0 || num_coins[i] < num_coins_used) {
                num_coins_used = num_coins[i];
            }
        }
    }

    // Print the number of coins used
    printf("Number of coins used: %d\n", num_coins_used);

    // Print the type and number of coins used
    printf("Coins used: ");
    for (i = 0; i < MAX_NUM_COINS; i++) {
        if (num_coins[i] > 0) {
            printf("%d x %d cent coin", num_coins[i], value[i]);
            if (i!= MAX_NUM_COINS - 1) {
                printf(", ");
            }
        }
    }
    printf("\n");

    // Print the total value of coins used
    total_value = num_coins_used * value[0];
    printf("Total value of coins used: %d cents\n", total_value);

    return 0;
}