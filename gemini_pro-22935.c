//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: synchronous
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <pthread.h>

#define STOCK_COUNT 10

typedef struct {
    char name[32];
    double price;
    double change;
} stock_t;

stock_t stocks[STOCK_COUNT] = {
    {"AAPL", 100.00, 0.00},
    {"GOOG", 500.00, 0.00},
    {"AMZN", 1000.00, 0.00},
    {"FB", 200.00, 0.00},
    {"TSLA", 300.00, 0.00},
    {"NVDA", 400.00, 0.00},
    {"INTC", 50.00, 0.00},
    {"IBM", 100.00, 0.00},
    {"MSFT", 200.00, 0.00},
    {"CSCO", 300.00, 0.00}
};

pthread_mutex_t lock;

void *stock_thread(void *arg) {
    while (1) {
        pthread_mutex_lock(&lock);
        for (int i = 0; i < STOCK_COUNT; i++) {
            stocks[i].change = (rand() % 100) / 100.0;
            stocks[i].price += stocks[i].change;
        }
        pthread_mutex_unlock(&lock);
        sleep(1);
    }
    return NULL;
}

void print_stocks() {
    printf("---------------------------------------------------------------------------\n");
    printf("Name\t\tPrice\t\tChange\n");
    printf("---------------------------------------------------------------------------\n");
    for (int i = 0; i < STOCK_COUNT; i++) {
        printf("%s\t\t%f\t\t%f\n", stocks[i].name, stocks[i].price, stocks[i].change);
    }
    printf("---------------------------------------------------------------------------\n");
}

int main() {
    pthread_t tid;
    pthread_create(&tid, NULL, stock_thread, NULL);

    while (1) {
        pthread_mutex_lock(&lock);
        print_stocks();
        pthread_mutex_unlock(&lock);
        sleep(1);
    }

    pthread_join(tid, NULL);
    return 0;
}