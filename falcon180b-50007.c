//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define MAX_COINS 1000

int coins[MAX_COINS];
int n;

void init() {
    for (int i = 0; i < MAX_COINS; i++) {
        coins[i] = 0;
    }
    n = 0;
}

void addCoin(int value) {
    if (n == MAX_COINS) {
        printf("Error: too many coins\n");
        exit(1);
    }
    coins[n++] = value;
}

int greedyAlgorithm(int target) {
    int result = 0;
    int i = n - 1;
    while (result < target && i >= 0) {
        if (coins[i] <= target) {
            result += coins[i];
            i--;
        } else {
            i--;
        }
    }
    return result;
}

int main() {
    init();
    addCoin(1);
    addCoin(2);
    addCoin(5);
    addCoin(10);
    addCoin(20);
    int target = 27;
    int result = greedyAlgorithm(target);
    printf("Greedy algorithm result: %d\n", result);
    return 0;
}