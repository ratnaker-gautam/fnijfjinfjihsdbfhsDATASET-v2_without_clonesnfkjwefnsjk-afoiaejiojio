//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_STOCKS 10

struct stock {
    char symbol[10];
    double price;
    double change;
};

struct stock stocks[NUM_STOCKS] = {{"AAPL", 100.0, 0.0},
                                     {"GOOG", 200.0, 0.0},
                                     {"MSFT", 300.0, 0.0},
                                     {"AMZN", 400.0, 0.0},
                                     {"FB", 500.0, 0.0},
                                     {"TSLA", 600.0, 0.0},
                                     {"NFLX", 700.0, 0.0},
                                     {"NVDA", 800.0, 0.0},
                                     {"INTC", 900.0, 0.0},
                                     {"CSCO", 1000.0, 0.0}};

void *update_stock_price(void *arg) {
    int i = *(int *) arg;
    while (1) {
        usleep(1000000); // update every second
        stocks[i].price += stocks[i].change;
        printf("Stock %s updated price: $%.2f\n", stocks[i].symbol, stocks[i].price);
    }
}

int main() {
    pthread_t threads[NUM_STOCKS];
    int i;

    for (i = 0; i < NUM_STOCKS; i++) {
        pthread_create(&threads[i], NULL, update_stock_price, (void *) &i);
    }

    while (1) {
        printf("Current stock prices:\n");
        for (i = 0; i < NUM_STOCKS; i++) {
            printf("Stock %s: $%.2f\n", stocks[i].symbol, stocks[i].price);
        }
        printf("\n");
        sleep(10); // update every 10 seconds
    }

    return 0;
}