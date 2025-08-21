//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
    int weight;
} Coin;

int compareCoins(const void* a, const void* b) {
    Coin* coin1 = (Coin*) a;
    Coin* coin2 = (Coin*) b;

    double ratio1 = (double) coin1->value / coin1->weight;
    double ratio2 = (double) coin2->value / coin2->weight;

    return ratio2 - ratio1;
}

int main() {
    // Initialize the RNG
    srand(time(NULL));

    // Create an array of coins
    Coin coins[100];
    for (int i = 0; i < 100; i++) {
        coins[i].value = rand() % 100 + 1;
        coins[i].weight = rand() % 20 + 1;
    }

    // Sort the coins by value-to-weight ratio
    qsort(coins, 100, sizeof(Coin), compareCoins);

    // Initialize Chip's bag
    int bagValue = 0;
    int bagWeight = 0;

    // Add coins to the bag until it's full
    for (int i = 0; i < 100; i++) {
        if (bagWeight + coins[i].weight <= 100) {
            bagValue += coins[i].value;
            bagWeight += coins[i].weight;
        }
    }

    // Print the results
    printf("Chip's Final Bag Value: %d\n", bagValue);
    printf("Chip's Final Bag Weight: %d\n", bagWeight);

    return 0;
}