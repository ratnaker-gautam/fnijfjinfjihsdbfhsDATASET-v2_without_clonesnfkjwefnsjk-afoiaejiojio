//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_COINS 6
#define MAX_VALUES 100
#define MAX_TRIES 1000

int main() {
    int coins[MAX_COINS] = { 1, 5, 10, 25, 50, 100 };
    int values[MAX_VALUES];
    int nValues;
    int i, j, k, total = 0;
    int tries = 0;

    srand(time(NULL));
    for (i = 0; i < MAX_VALUES; i++) {
        values[i] = rand() % 101;
    }
    nValues = rand() % (MAX_VALUES - 1) + 1;

    for (i = 0; i < nValues; i++) {
        total += values[i];
    }

    printf("Total value: $%d\n", total);

    for (i = 0; i < nValues; i++) {
        printf("Value %d: $%d\n", i + 1, values[i]);
    }

    for (i = 0; i < MAX_COINS; i++) {
        for (j = 0; j < MAX_VALUES; j++) {
            if (values[j] <= coins[i]) {
                break;
            }
        }
        if (j == MAX_VALUES) {
            printf("Coin %d not used\n", i + 1);
        }
    }

    while (tries < MAX_TRIES) {
        for (i = 0; i < nValues; i++) {
            for (j = 0; j < MAX_COINS; j++) {
                if (values[i] <= coins[j]) {
                    if (tries == 0) {
                        printf("Using %d cent coin for value $%d\n", coins[j], values[i]);
                    }
                    values[i] -= coins[j];
                    tries++;
                    break;
                }
            }
        }
        if (tries == MAX_TRIES) {
            printf("Could not make change\n");
            break;
        }
    }

    return 0;
}