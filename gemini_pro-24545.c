//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define STOCK_COUNT 10

typedef struct {
    char *symbol;
    double price;
    double change;
} Stock;

void print_stock(Stock *stock) {
    printf("%s: $%.2f (%.2f%%)", stock->symbol, stock->price, stock->change);
}

double calculate_change(double old_price, double new_price) {
    return (new_price - old_price) / old_price * 100;
}

int main() {
    // Initialize the stock list
    Stock stocks[STOCK_COUNT] = {
        {"AAPL", 100.00, 0.00},
        {"GOOGL", 120.00, 0.00},
        {"AMZN", 150.00, 0.00},
        {"TSLA", 180.00, 0.00},
        {"FB", 200.00, 0.00},
        {"BRK.B", 220.00, 0.00},
        {"JPM", 240.00, 0.00},
        {"WFC", 260.00, 0.00},
        {"BAC", 280.00, 0.00},
        {"C", 300.00, 0.00},
    };

    // Generate random stock prices
    for (int i = 0; i < STOCK_COUNT; i++) {
        // Generate a random percentage change between -1% and 1%
        double change = ((double)rand() / RAND_MAX * 2 - 1) / 100;

        // Apply the change to the stock price
        stocks[i].price = stocks[i].price * (1 + change);

        // Calculate the change in percentage
        stocks[i].change = calculate_change(stocks[i].price, stocks[i].price);
    }

    // Print the stock list
    for (int i = 0; i < STOCK_COUNT; i++) {
        print_stock(&stocks[i]);
        printf("\n");
    }

    return 0;
}