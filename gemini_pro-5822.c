//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of stocks to track
#define MAX_STOCKS 10

// Define the structure of a stock
typedef struct {
    char symbol[10];
    float price;
    float change;
} stock_t;

// Define the structure of the stock market tracker
typedef struct {
    stock_t stocks[MAX_STOCKS];
    int num_stocks;
} stock_market_tracker_t;

// Function to create a new stock market tracker
stock_market_tracker_t *create_stock_market_tracker() {
    stock_market_tracker_t *tracker = (stock_market_tracker_t *)malloc(sizeof(stock_market_tracker_t));
    if (tracker == NULL) {
        return NULL;
    }

    tracker->num_stocks = 0;

    return tracker;
}

// Function to add a stock to the tracker
int add_stock_to_tracker(stock_market_tracker_t *tracker, const char *symbol, float price, float change) {
    if (tracker->num_stocks >= MAX_STOCKS) {
        return -1;
    }

    strcpy(tracker->stocks[tracker->num_stocks].symbol, symbol);
    tracker->stocks[tracker->num_stocks].price = price;
    tracker->stocks[tracker->num_stocks].change = change;
    tracker->num_stocks++;

    return 0;
}

// Function to print the stock market tracker
void print_stock_market_tracker(stock_market_tracker_t *tracker) {
    printf("Stock Market Tracker\n");
    printf("--------------------\n");
    printf("Symbol\tPrice\tChange\n");
    for (int i = 0; i < tracker->num_stocks; i++) {
        printf("%s\t%.2f\t%.2f\n", tracker->stocks[i].symbol, tracker->stocks[i].price, tracker->stocks[i].change);
    }
}

// Function to free the memory allocated for the tracker
void free_stock_market_tracker(stock_market_tracker_t *tracker) {
    free(tracker);
}

int main() {
    // Create a new stock market tracker
    stock_market_tracker_t *tracker = create_stock_market_tracker();
    if (tracker == NULL) {
        return -1;
    }

    // Add some stocks to the tracker
    add_stock_to_tracker(tracker, "AAPL", 100.00, 1.00);
    add_stock_to_tracker(tracker, "GOOG", 120.00, 2.00);
    add_stock_to_tracker(tracker, "MSFT", 90.00, 3.00);

    // Print the stock market tracker
    print_stock_market_tracker(tracker);

    // Free the memory allocated for the tracker
    free_stock_market_tracker(tracker);

    return 0;
}