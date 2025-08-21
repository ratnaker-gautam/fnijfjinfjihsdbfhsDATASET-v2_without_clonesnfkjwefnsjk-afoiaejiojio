//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

#define MAX_COINS 1000

int main() {
    int coins[MAX_COINS];
    int n, i, j, max_value = 0;

    // Initialize the coins array with the values of the coins
    for (i = 0; i < MAX_COINS; i++) {
        coins[i] = i + 1;
    }

    // Get the number of coins from the user
    printf("Enter the number of coins: ");
    scanf("%d", &n);

    // Sort the coins in descending order
    for (i = 0; i < n; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (coins[j] < coins[j + 1]) {
                int temp = coins[j];
                coins[j] = coins[j + 1];
                coins[j + 1] = temp;
            }
        }
    }

    // Print the coins array
    printf("Coins in descending order: ");
    for (i = 0; i < n; i++) {
        printf("%d ", coins[i]);
    }
    printf("\n");

    // Initialize the max_value variable with the value of the first coin
    max_value = coins[0];

    // Calculate the maximum value that can be obtained using the greedy algorithm
    for (i = 0; i < n; i++) {
        if (coins[i] <= max_value + 1) {
            max_value += coins[i];
        }
    }

    // Print the maximum value that can be obtained
    printf("Maximum value that can be obtained: %d\n", max_value);

    return 0;
}