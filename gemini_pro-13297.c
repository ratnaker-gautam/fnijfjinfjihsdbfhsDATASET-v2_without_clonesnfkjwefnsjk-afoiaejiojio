//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store stock data
typedef struct stock {
    char symbol[10];
    char name[50];
    double price;
    double change;
} stock;

// Function to compare stocks by price
int compare_stocks_by_price(const void *a, const void *b) {
    const stock *stock1 = (const stock *)a;
    const stock *stock2 = (const stock *)b;
    return stock1->price - stock2->price;
}

// Function to compare stocks by change
int compare_stocks_by_change(const void *a, const void *b) {
    const stock *stock1 = (const stock *)a;
    const stock *stock2 = (const stock *)b;
    return stock1->change - stock2->change;
}

// Function to print stock data
void print_stock(stock *stock) {
    printf("%s (%s) $%.2f (%.2f%%)\n", stock->symbol, stock->name, stock->price, stock->change);
}

int main() {
    // Create an array of stocks
    stock stocks[] = {
        {"AAPL", "Apple Inc.", 170.50, 1.23},
        {"GOOG", "Alphabet Inc.", 1010.50, 2.45},
        {"MSFT", "Microsoft Corp.", 265.50, 1.56},
        {"AMZN", "Amazon.com Inc.", 1980.50, 3.12},
        {"TSLA", "Tesla Inc.", 700.50, 4.67}
    };

    // Get the number of stocks
    int num_stocks = sizeof(stocks) / sizeof(stock);

    // Sort the stocks by price
    qsort(stocks, num_stocks, sizeof(stock), compare_stocks_by_price);

    // Print the stocks sorted by price
    printf("Stocks sorted by price:\n");
    for (int i = 0; i < num_stocks; i++) {
        print_stock(&stocks[i]);
    }

    // Sort the stocks by change
    qsort(stocks, num_stocks, sizeof(stock), compare_stocks_by_change);

    // Print the stocks sorted by change
    printf("\nStocks sorted by change:\n");
    for (int i = 0; i < num_stocks; i++) {
        print_stock(&stocks[i]);
    }

    return 0;
}