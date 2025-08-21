//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define NUM_STOCKS 10
#define NUM_THREADS 5
#define TICK_RATE 500000 // 0.5 seconds

typedef struct {
    char symbol[10];
    int price;
    int change;
} Stock;

Stock stocks[NUM_STOCKS];

void *update_stock_price(void *arg) {
    int idx = *(int *) arg;
    while (1) {
        srand(time(NULL));
        int change = rand() % 20 - 10;
        stocks[idx].price += change;
        stocks[idx].change = change;
        printf("Stock %s price updated: $%d (%+d)\n", stocks[idx].symbol, stocks[idx].price, change);
        sleep(TICK_RATE);
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < NUM_STOCKS; i++) {
        stocks[i].symbol[0] = 'A' + i;
        stocks[i].symbol[1] = '\0';
        stocks[i].price = rand() % 100;
        stocks[i].change = 0;
    }

    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, update_stock_price, &ids[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}