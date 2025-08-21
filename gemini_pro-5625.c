//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STOCK_COUNT 5

typedef struct {
    char symbol[10];
    double price;
    double change;
} Stock;

void print_stock(Stock *stock) {
    printf("%s: $%.2f (%.2f%%)\n", stock->symbol, stock->price, stock->change);
}

int main() {
    // Create an array of stocks
    Stock stocks[STOCK_COUNT] = {
        {"AAPL", 120.00, 1.00},
        {"GOOG", 100.00, 2.00},
        {"AMZN", 90.00, 3.00},
        {"FB", 80.00, 4.00},
        {"TSLA", 70.00, 5.00}
    };

    // Print the current stock prices
    printf("Current Stock Prices:\n");
    for (int i = 0; i < STOCK_COUNT; i++) {
        print_stock(&stocks[i]);
    }

    // Simulate a stock market update
    for (int i = 0; i < STOCK_COUNT; i++) {
        // Randomly generate a price change
        double change = (rand() % 11) / 10.0;

        // Update the stock price
        stocks[i].price += change;

        // Calculate the percentage change
        stocks[i].change = (change / stocks[i].price) * 100.0;
    }

    // Print the updated stock prices
    printf("\nUpdated Stock Prices:\n");
    for (int i = 0; i < STOCK_COUNT; i++) {
        print_stock(&stocks[i]);
    }

    return 0;
}