//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <time.h>

#define NUM_STOCKS 5
#define NUM_SOURCES 3
#define MAX_BUFFER 100

// Structure to hold stock information
typedef struct {
    char symbol[10];
    double price;
    pthread_mutex_t lock;
} Stock;

// Global array of stocks
Stock stocks[NUM_STOCKS];

// Function to simulate fetching stock prices from an external source
double fetch_stock_price(const char* symbol) {
    // Simulate fetching the price with random fluctuations
    return (rand() % 10000) / 100.0;
}

// Thread function to update stock prices
void* update_stock_prices(void* arg) {
    int source_id = *((int*)arg);
    for (int i = 0; i < NUM_STOCKS; i++) {
        double new_price = fetch_stock_price(stocks[i].symbol);

        // Lock the stock to update its price
        pthread_mutex_lock(&stocks[i].lock);
        stocks[i].price = new_price;
        pthread_mutex_unlock(&stocks[i].lock);

        printf("Source %d updated %s to %.2f\n", source_id, stocks[i].symbol, new_price);
        sleep(1); // Simulate time taken to fetch data
    }
    return NULL;
}

// Function to display stock prices
void display_stock_prices() {
    printf("\nCurrent Stock Prices:\n");
    for (int i = 0; i < NUM_STOCKS; i++) {
        pthread_mutex_lock(&stocks[i].lock);
        printf("%s: %.2f\n", stocks[i].symbol, stocks[i].price);
        pthread_mutex_unlock(&stocks[i].lock);
    }
}

int main() {
    srand(time(NULL));

    // Initialize stock symbols and prices
    strcpy(stocks[0].symbol, "AAPL");
    strcpy(stocks[1].symbol, "GOOGL");
    strcpy(stocks[2].symbol, "AMZN");
    strcpy(stocks[3].symbol, "MSFT");
    strcpy(stocks[4].symbol, "TSLA");

    for (int i = 0; i < NUM_STOCKS; i++) {
        stocks[i].price = fetch_stock_price(stocks[i].symbol);
        pthread_mutex_init(&stocks[i].lock, NULL);
    }

    // Create threads to update stock prices from different sources
    pthread_t threads[NUM_SOURCES];
    int source_ids[NUM_SOURCES];

    for (int i = 0; i < NUM_SOURCES; i++) {
        source_ids[i] = i + 1;
        pthread_create(&threads[i], NULL, update_stock_prices, (void*)&source_ids[i]);
    }

    // Wait for all threads to complete
    for (int i = 0; i < NUM_SOURCES; i++) {
        pthread_join(threads[i], NULL);
    }

    // Display final stock prices
    display_stock_prices();

    // Cleanup
    for (int i = 0; i < NUM_STOCKS; i++) {
        pthread_mutex_destroy(&stocks[i].lock);
    }

    return 0;
}