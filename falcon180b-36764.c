//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 5

int coins[5] = {1, 2, 5, 10, 25};
int num_coins = 5;

int min_coins(int amount) {
    int i, min_coins = 9999;
    for (i = 0; i < num_coins; i++) {
        if (coins[i] <= amount) {
            int j;
            for (j = i; j < num_coins; j++) {
                if (coins[j] <= amount) {
                    int k;
                    for (k = j; k < num_coins; k++) {
                        if (coins[k] <= amount) {
                            int num_coins_used = coins[i] + coins[j] + coins[k];
                            if (num_coins_used < min_coins) {
                                min_coins = num_coins_used;
                            }
                        }
                    }
                }
            }
        }
    }
    return min_coins;
}

void *thread_func(void *param) {
    int i, amount = *(int *)param;
    int min_coins_used = min_coins(amount);
    printf("Thread %d: %d coins used to make %d\n", *(int *)param, min_coins_used, amount);
    return NULL;
}

int main() {
    int i;
    pthread_t threads[NUM_THREADS];
    int amounts[NUM_THREADS] = {25, 50, 75, 100, 125};

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &amounts[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}