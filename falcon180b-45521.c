//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <string.h>

#define MAX_STOCKS 10
#define MAX_THREADS 5

typedef struct {
    char name[20];
    float price;
    int thread_id;
} stock_t;

void *update_stock_price(void *arg) {
    stock_t *stock = (stock_t *) arg;
    int i;

    for (i = 0; i < 10; i++) {
        stock->price += (rand() % 10) / 100;
        printf("Stock %s updated by thread %d: $%.2f\n", stock->name, stock->thread_id, stock->price);
        sleep(1);
    }

    pthread_exit(0);
}

int main() {
    int i;
    pthread_t threads[MAX_THREADS];
    stock_t stocks[MAX_STOCKS] = {{"AAPL", 100}, {"GOOG", 200}, {"MSFT", 300}, {"AMZN", 400}, {"FB", 500}, {"NFLX", 600}, {"TSLA", 700}, {"TWTR", 800}, {"SNAP", 900}, {"UBER", 1000}};

    srand(time(0));

    for (i = 0; i < MAX_THREADS; i++) {
        int j;
        int stock_index = rand() % MAX_STOCKS;

        printf("Assigning stock %s to thread %d\n", stocks[stock_index].name, i + 1);

        stocks[stock_index].thread_id = i + 1;

        pthread_create(&threads[i], NULL, update_stock_price, &stocks[stock_index]);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}