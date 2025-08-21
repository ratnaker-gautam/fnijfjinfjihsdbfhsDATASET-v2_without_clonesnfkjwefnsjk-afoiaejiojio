//MISTRAL-7B DATASET v1.0 Category: Greedy Algorithms ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>

#define N 6

typedef struct {
    int value;
    int count;
} Coin;

void find_coins(int amount, Coin coins[]) {
    int i;
    for (i = 0; i < N; i++) {
        if (amount >= coins[i].value) {
            coins[i].count = amount / coins[i].value;
            amount %= coins[i].value;
        }
    }
}

int main() {
    int amount;
    Coin coins[N] = {
        {1, 0},
        {5, 0},
        {10, 0},
        {25, 0},
        {50, 0},
        {100, 0}
    };

    printf("Enter the amount:\n");
    scanf("%d", &amount);

    printf("Initial state:\n");
    print_coins(coins, N);

    find_coins(amount, coins);

    printf("\nMinimum number of coins required:\n");
    print_coins(coins, N);

    return 0;
}

void print_coins(Coin coins[], int size) {
    int i;
    printf("| ");
    for (i = 0; i < size; i++) {
        printf("%d coin%s: %d\t| ", coins[i].value, coins[i].value > 1 ? "s" : "", coins[i].count);
    }
    printf("\n--------------------------------------------------\n");
}