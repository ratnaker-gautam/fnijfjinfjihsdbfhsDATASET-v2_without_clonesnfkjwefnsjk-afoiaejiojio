//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store stock data
typedef struct stock {
    char symbol[10];  // Stock symbol
    float price;       // Current stock price
    float change;      // Change in stock price since last update
} stock_t;

// Array of stocks to track
stock_t stocks[] = {
    {"AAPL", 150.00, 0.00},
    {"GOOG", 1000.00, 0.00},
    {"AMZN", 1800.00, 0.00},
    {"TSLA", 700.00, 0.00},
    {"MSFT", 200.00, 0.00}
};

// Number of stocks to track
#define NUM_STOCKS (sizeof(stocks) / sizeof(stock_t))

// Function to update stock prices
void update_stock_prices(stock_t *stocks, int num_stocks) {
    for (int i = 0; i < num_stocks; i++) {
        // Randomly generate a change in stock price
        stocks[i].change = (rand() % 100) / 100.00;

        // Update the current stock price
        stocks[i].price += stocks[i].change;
    }
}

// Function to print stock data
void print_stock_data(stock_t *stocks, int num_stocks) {
    printf("---------------------------------------------------------------------\n");
    printf("| Symbol | Current Price | Change | Percentage Change |\n");
    printf("---------------------------------------------------------------------\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("| %s | $%.2f | $%.2f | %.2f%% |\n",
               stocks[i].symbol, stocks[i].price, stocks[i].change, (stocks[i].change / stocks[i].price) * 100);
    }
    printf("---------------------------------------------------------------------\n");
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Continuously update and print stock prices
    while (1) {
        // Update stock prices
        update_stock_prices(stocks, NUM_STOCKS);

        // Print stock data
        print_stock_data(stocks, NUM_STOCKS);

        // Sleep for 1 second
        sleep(1);
    }

    return 0;
}