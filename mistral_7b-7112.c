//MISTRAL-7B DATASET v1.0 Category: Greedy Algorithms ; Style: realistic
#include <stdio.h>
#include <stdlib.h>

#define MAX_AMOUNT 1000
#define COINS_COUNT 5

int coins[COINS_COUNT] = {1, 5, 10, 25, 50};
int amounts[MAX_AMOUNT + 1];

void initialize_amounts() {
    for (int i = 0; i <= MAX_AMOUNT; i++) {
        amounts[i] = i;
    }
}

void greedy_change(int amount) {
    for (int i = 0; i < COINS_COUNT; i++) {
        while (amount >= coins[i]) {
            amount -= coins[i];
            amounts[amount] = amounts[amount] - 1;
        }
    }
}

int main() {
    int change;

    initialize_amounts();

    printf("Enter the amount of change: ");
    scanf("%d", &change);

    if (change > MAX_AMOUNT) {
        printf("Invalid amount of change.\n");
        return 1;
    }

    greedy_change(change);

    printf("Minimum number of coins required: ");
    for (int i = change; i >= 0; i--) {
        if (amounts[i] > 0) {
            printf("%d ", i);
            amounts[i]--;
        }
    }

    printf("\n");

    return 0;
}