//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>

// List of stock symbols
char *symbols[] = {"AAPL", "GOOG", "AMZN", "MSFT", "FB"};

// List of stock prices
int prices[] = {100, 200, 300, 400, 500};

// Number of stocks
int num_stocks = sizeof(symbols) / sizeof(symbols[0]);

//Mutex to protect global variable
pthread_mutex_t mutex;

// Function to update a stock price
void *update_stock_price(void *arg) {
    // Get the stock symbol
    char *symbol = (char *)arg;
    
    // Acquire the mutex lock
    pthread_mutex_lock(&mutex);

    // Update the stock price
    prices[get_stock_index(symbol)] = rand() % 100;  

    // Release the mutex lock
    pthread_mutex_unlock(&mutex);
    
    return NULL;
}

// Function to get the index of a stock symbol
int get_stock_index(char *symbol) {
    for (int i = 0; i < num_stocks; i++) {
        if (strcmp(symbols[i], symbol) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to print the stock prices
void print_stock_prices() {
    for (int i = 0; i < num_stocks; i++) {
        printf("%s: %d\n", symbols[i], prices[i]);
    }
}

int main() {
    // Initialize the mutex lock
    pthread_mutex_init(&mutex, NULL);

    // Create a thread for each stock
    pthread_t threads[num_stocks];
    for (int i = 0; i < num_stocks; i++) {
        pthread_create(&threads[i], NULL, &update_stock_price, (void *)symbols[i]);
    }

    // Join all the threads
    for (int i = 0; i < num_stocks; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the stock prices
    print_stock_prices();

    // Destroy the mutex lock
    pthread_mutex_destroy(&mutex);

    return 0;
}