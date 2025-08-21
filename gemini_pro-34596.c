//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store stock data
typedef struct stock {
    char *symbol;
    double price;
    double change;
    double percentChange;
} stock;

// Function to compare stocks by price
int compareStocksByPrice(const void *a, const void *b) {
    stock *stock1 = (stock *)a;
    stock *stock2 = (stock *)b;

    return stock1->price - stock2->price;
}

// Function to compare stocks by change
int compareStocksByChange(const void *a, const void *b) {
    stock *stock1 = (stock *)a;
    stock *stock2 = (stock *)b;

    return stock1->change - stock2->change;
}

// Function to compare stocks by percent change
int compareStocksByPercentChange(const void *a, const void *b) {
    stock *stock1 = (stock *)a;
    stock *stock2 = (stock *)b;

    return stock1->percentChange - stock2->percentChange;
}

// Function to print stock data
void printStock(stock *stock) {
    printf("%s: $%.2f (%.2f%%)\n", stock->symbol, stock->price, stock->percentChange);
}

// Main function
int main() {
    // Array of stock data
    stock stocks[] = {
        {"AAPL", 150.00, 0.50, 0.33},
        {"GOOG", 1100.00, 10.00, 0.91},
        {"AMZN", 2000.00, 20.00, 1.00},
        {"TSLA", 800.00, 15.00, 1.88},
        {"BRK.A", 460000.00, 500.00, 0.11},
        {"JPM", 120.00, 1.00, 0.83},
        {"BAC", 40.00, 0.50, 1.25},
        {"WMT", 130.00, 1.50, 1.15},
        {"DIS", 180.00, 2.00, 1.11},
        {"NFLX", 300.00, 5.00, 1.67},
    };

    // Number of stocks
    int numStocks = sizeof(stocks) / sizeof(stock);

    // Sort stocks by price
    qsort(stocks, numStocks, sizeof(stock), compareStocksByPrice);

    // Print stocks sorted by price
    printf("Stocks sorted by price:\n");
    for (int i = 0; i < numStocks; i++) {
        printStock(&stocks[i]);
    }

    // Sort stocks by change
    qsort(stocks, numStocks, sizeof(stock), compareStocksByChange);

    // Print stocks sorted by change
    printf("\nStocks sorted by change:\n");
    for (int i = 0; i < numStocks; i++) {
        printStock(&stocks[i]);
    }

    // Sort stocks by percent change
    qsort(stocks, numStocks, sizeof(stock), compareStocksByPercentChange);

    // Print stocks sorted by percent change
    printf("\nStocks sorted by percent change:\n");
    for (int i = 0; i < numStocks; i++) {
        printStock(&stocks[i]);
    }

    return 0;
}