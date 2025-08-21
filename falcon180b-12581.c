//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_COINS 6
#define MAX_VALUES 100

int main() {
    int values[MAX_VALUES];
    int coins[MAX_COINS] = {1, 5, 10, 25, 50, 100};
    int num_values = 0, num_coins = 0;
    int i, j, k;
    int min_coins = 0;

    srand(time(NULL));
    for (i = 0; i < MAX_VALUES; i++) {
        values[i] = rand() % 101;
        num_values++;
    }

    for (i = 0; i < MAX_COINS; i++) {
        for (j = 0; j < num_values; j++) {
            if (values[j] % coins[i] == 0) {
                num_coins++;
                break;
            }
        }
    }

    printf("Number of values: %d\n", num_values);
    printf("Number of coins: %d\n", num_coins);

    int **coins_used = (int **)malloc(num_coins * sizeof(int *));
    for (i = 0; i < num_coins; i++) {
        coins_used[i] = (int *)malloc(num_values * sizeof(int));
        for (j = 0; j < num_values; j++) {
            coins_used[i][j] = 0;
        }
    }

    for (i = 0; i < num_values; i++) {
        for (j = 0; j < num_coins; j++) {
            if (values[i] % coins[j] == 0) {
                coins_used[j][i] = 1;
                break;
            }
        }
    }

    for (i = 0; i < num_coins; i++) {
        printf("Coin %d used: ", coins[i]);
        for (j = 0; j < num_values; j++) {
            printf("%d ", coins_used[i][j]);
        }
        printf("\n");
    }

    free(coins_used);
    return 0;
}