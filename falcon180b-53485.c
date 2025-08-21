//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_COINS 5
#define MAX_VALUES 20

int main() {
    int values[MAX_VALUES] = {1, 2, 5, 10, 20};
    int n = sizeof(values) / sizeof(values[0]);
    int coins[MAX_COINS];
    int i, j, k, total_coins = 0;
    srand(time(NULL));

    // Initialize coins array with random values
    for (i = 0; i < MAX_COINS; i++) {
        coins[i] = rand() % MAX_COINS;
        total_coins += coins[i];
    }

    // Sort values array in descending order
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (values[i] < values[j]) {
                int temp = values[i];
                values[i] = values[j];
                values[j] = temp;
            }
        }
    }

    // Greedy algorithm to find the minimum number of coins required
    int min_coins = 0;
    for (i = n - 1; i >= 0; i--) {
        if (total_coins >= values[i]) {
            total_coins -= values[i];
            min_coins++;
        }
    }

    // Print results
    printf("Values: ");
    for (i = 0; i < n; i++) {
        printf("%d ", values[i]);
    }
    printf("\n");

    printf("Minimum number of coins required: %d\n", min_coins);

    return 0;
}