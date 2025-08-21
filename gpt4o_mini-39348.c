//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <unistd.h>

#define NUM_STOCKS 5
#define UPDATE_INTERVAL 3

const char *stocks[NUM_STOCKS] = {"AAPL", "GOOGL", "AMZN", "MSFT", "TSLA"};
float prices[NUM_STOCKS];
pthread_mutex_t lock;

void *update_stock_prices(void *arg) {
    while (1) {
        pthread_mutex_lock(&lock);
        for (int i = 0; i < NUM_STOCKS; i++) {
            // Simulating stock price changes
            prices[i] += (rand() % 200 - 100) / 100.0; // Change the stock price randomly within ±1
            if (prices[i] < 0) prices[i] = 0; // Stock price should not go below zero
        }
        pthread_mutex_unlock(&lock);
        sleep(UPDATE_INTERVAL);
    }
    return NULL;
}

void *display_stock_prices(void *arg) {
    while (1) {
        pthread_mutex_lock(&lock);
        printf("\nCurrent Stock Prices:\n");
        for (int i = 0; i < NUM_STOCKS; i++) {
            printf("%s: $%.2f\n", stocks[i], prices[i]);
        }
        pthread_mutex_unlock(&lock);
        sleep(1); // Refresh rate of 1 second for displaying prices
    }
    return NULL;
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    pthread_t update_thread, display_thread;

    // Initialize prices
    for (int i = 0; i < NUM_STOCKS; i++) {
        prices[i] = (rand() % 1000) / 10.0; // Initialize with random prices between 0 and 100
    }

    pthread_mutex_init(&lock, NULL);

    // Create threads for updating prices and displaying them
    pthread_create(&update_thread, NULL, update_stock_prices, NULL);
    pthread_create(&display_thread, NULL, display_stock_prices, NULL);

    // Wait for threads to finish (they won't in this case)
    pthread_join(update_thread, NULL);
    pthread_join(display_thread, NULL);

    // Clean up
    pthread_mutex_destroy(&lock);
    return 0;
}