//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Structure to represent a stock
typedef struct {
    char *name;
    double price;
} Stock;

// Mutex to protect shared data
pthread_mutex_t mutex;

// Thread function to track a stock
void *track_stock(void *arg) {
    Stock *stock = (Stock *)arg;

    // Continuously update the stock price
    while (1) {
        // Lock the mutex to protect shared data
        pthread_mutex_lock(&mutex);

        // Update the stock price
        stock->price += (rand() % 10) - 5;

        // Unlock the mutex
        pthread_mutex_unlock(&mutex);

        // Sleep for a random amount of time
        sleep(rand() % 5);
    }

    return NULL;
}

int main() {
    // Create a pool of stocks
    Stock stocks[] = {
        {"Apple", 100.0},
        {"Google", 80.0},
        {"Microsoft", 90.0},
        {"Amazon", 110.0},
        {"Tesla", 120.0}
    };

    // Create a thread for each stock
    pthread_t threads[sizeof(stocks) / sizeof(Stock)];
    for (int i = 0; i < sizeof(stocks) / sizeof(Stock); i++) {
        pthread_create(&threads[i], NULL, track_stock, &stocks[i]);
    }

    // Join all threads
    for (int i = 0; i < sizeof(stocks) / sizeof(Stock); i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the final stock prices
    for (int i = 0; i < sizeof(stocks) / sizeof(Stock); i++) {
        printf("%s: %f\n", stocks[i].name, stocks[i].price);
    }

    return 0;
}