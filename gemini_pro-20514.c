//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_STOCKS 10
#define NUM_THREADS 4

typedef struct {
    char *symbol;
    double price;
} stock_t;

typedef struct {
    stock_t *stocks;
    int num_stocks;
    int start_idx;
    int end_idx;
} thread_data_t;

void *update_stocks(void *arg) {
    thread_data_t *data = (thread_data_t *)arg;

    for (int i = data->start_idx; i < data->end_idx; i++) {
        // Simulate stock price updates
        data->stocks[i].price += (rand() % 100) / 100.0;
    }

    return NULL;
}

int main() {
    // Initialize stock data
    stock_t stocks[NUM_STOCKS];
    for (int i = 0; i < NUM_STOCKS; i++) {
        stocks[i].symbol = malloc(10);
        sprintf(stocks[i].symbol, "STOCK%d", i);
        stocks[i].price = (rand() % 1000) / 10.0;
    }

    // Create thread pool
    pthread_t threads[NUM_THREADS];
    thread_data_t thread_data[NUM_THREADS];

    int stocks_per_thread = NUM_STOCKS / NUM_THREADS;
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].stocks = stocks;
        thread_data[i].num_stocks = NUM_STOCKS;
        thread_data[i].start_idx = i * stocks_per_thread;
        thread_data[i].end_idx = (i + 1) * stocks_per_thread;

        pthread_create(&threads[i], NULL, update_stocks, &thread_data[i]);
    }

    // Join threads and print updated stock prices
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Updated stock prices:\n");
    for (int i = 0; i < NUM_STOCKS; i++) {
        printf("%s: $%.2f\n", stocks[i].symbol, stocks[i].price);
    }

    // Free memory
    for (int i = 0; i < NUM_STOCKS; i++) {
        free(stocks[i].symbol);
    }

    return 0;
}