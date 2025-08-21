//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <unistd.h>

#define NUM_STOCKS 5
#define UPDATE_INTERVAL 1 // seconds

// Stock structure
typedef struct {
    char symbol[10];
    float price;
} Stock;

// Global array of stocks
Stock stocks[NUM_STOCKS];

// Mutex for synchronizing access to stocks
pthread_mutex_t stock_mutex;

// Function to simulate price updates for a stock
void* update_stock(void* arg) {
    Stock* stock = (Stock*)arg;
    while (1) {
        pthread_mutex_lock(&stock_mutex);
        
        // Randomly adjust the stock price
        float change = ((float)(rand() % 200) - 100) / 100.0; // Change between -1.0 and 1.0
        stock->price += change;
        
        printf("Updated %s price to: %.2f\n", stock->symbol, stock->price);
        
        pthread_mutex_unlock(&stock_mutex);
        sleep(UPDATE_INTERVAL);
    }
    return NULL;
}

// Function to display stock prices
void* display_prices(void* arg) {
    while (1) {
        pthread_mutex_lock(&stock_mutex);
        
        printf("\nCurrent Stock Prices:\n");
        for (int i = 0; i < NUM_STOCKS; i++) {
            printf("%s: %.2f\n", stocks[i].symbol, stocks[i].price);
        }
        
        pthread_mutex_unlock(&stock_mutex);
        sleep(UPDATE_INTERVAL);
    }
    return NULL;
}

// Main function
int main() {
    srand(time(NULL)); // Seed for random number generation
    pthread_t stock_threads[NUM_STOCKS];
    pthread_t display_thread;

    // Initialize stock data
    const char* stock_symbols[NUM_STOCKS] = {"APPL", "GOOGL", "TSLA", "AMZN", "MSFT"};
    for (int i = 0; i < NUM_STOCKS; i++) {
        snprintf(stocks[i].symbol, sizeof(stocks[i].symbol), "%s", stock_symbols[i]);
        stocks[i].price = rand() % 1000; // Initial price between 0 and 999
    }

    // Initialize mutex
    if (pthread_mutex_init(&stock_mutex, NULL) != 0) {
        perror("Mutex initialization failed");
        return EXIT_FAILURE;
    }

    // Create threads for updating stock prices
    for (int i = 0; i < NUM_STOCKS; i++) {
        if (pthread_create(&stock_threads[i], NULL, update_stock, &stocks[i]) != 0) {
            perror("Failed to create stock update thread");
            return EXIT_FAILURE;
        }
    }

    // Create thread for displaying stock prices
    if (pthread_create(&display_thread, NULL, display_prices, NULL) != 0) {
        perror("Failed to create display thread");
        return EXIT_FAILURE;
    }

    // Wait for stock update threads to finish (they won't in this example)
    for (int i = 0; i < NUM_STOCKS; i++) {
        pthread_join(stock_threads[i], NULL);
    }

    // Wait for display thread to finish (it won't in this example)
    pthread_join(display_thread, NULL);

    // Clean up mutex
    pthread_mutex_destroy(&stock_mutex);
    return 0;
}