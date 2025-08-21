//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <pthread.h>

#define STOCKS 10
#define MAX_SYMBOL_SIZE 10

typedef struct {
    char symbol[MAX_SYMBOL_SIZE + 1];
    double price;
    double change;
} stock_t;

stock_t stocks[STOCKS];
pthread_mutex_t mutex;

void *update_stock(void *arg) {
    stock_t *stock = (stock_t *)arg;
    while (1) {
        pthread_mutex_lock(&mutex);
        stock->price += (rand() % 100) / 100.0;
        stock->change = (stock->price - stock->price) / stock->price;
        pthread_mutex_unlock(&mutex);
        sleep(1);
    }
    return NULL;
}

int main() {
    pthread_t threads[STOCKS];
    int i;

    pthread_mutex_init(&mutex, NULL);

    for (i = 0; i < STOCKS; i++) {
        sprintf(stocks[i].symbol, "STOCK%d", i + 1);
        stocks[i].price = rand() % 100;
        stocks[i].change = 0.0;
        pthread_create(&threads[i], NULL, update_stock, &stocks[i]);
    }

    while (1) {
        pthread_mutex_lock(&mutex);
        printf("================================================\n");
        printf("                Stock Market Tracker             \n");
        printf("================================================\n");
        printf("Symbol\t\tPrice\t\tChange\n");
        printf("------------------------------------------------\n");
        for (i = 0; i < STOCKS; i++) {
            printf("%s\t\t%.2f\t\t%.2f%%\n", stocks[i].symbol, stocks[i].price, stocks[i].change * 100);
        }
        printf("================================================\n");
        printf("Press Ctrl+C to exit\n");
        pthread_mutex_unlock(&mutex);
        sleep(1);
    }

    for (i = 0; i < STOCKS; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&mutex);
    return 0;
}