//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of stocks to track
#define MAX_STOCKS 100

// Define the structure of a stock
typedef struct stock {
    char symbol[10];
    double price;
    double change;
} stock_t;

// Function to compare two stocks by their prices
int compare_stocks(const void *a, const void *b) {
    const stock_t *stock1 = (const stock_t *)a;
    const stock_t *stock2 = (const stock_t *)b;

    return stock1->price - stock2->price;
}

// Function to print the stock market tracker
void print_stock_market_tracker(stock_t *stocks, int num_stocks) {
    printf("Stock Market Tracker\n");
    printf("--------------------\n");
    printf("%-10s %-10s %-10s\n", "Symbol", "Price", "Change");
    printf("--------------------\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%-10s $%-10.2f %+10.2f\n", stocks[i].symbol, stocks[i].price, stocks[i].change);
    }
    printf("--------------------\n");
}

int main() {
    // Create an array of stocks
    stock_t stocks[MAX_STOCKS];

    // Initialize the stocks array with some sample data
    stocks[0] = (stock_t){"AAPL", 150.00, 1.00};
    stocks[1] = (stock_t){"GOOG", 850.00, -2.50};
    stocks[2] = (stock_t){"AMZN", 1200.00, 3.50};
    stocks[3] = (stock_t){"TSLA", 600.00, -1.00};
    stocks[4] = (stock_t){"NFLX", 300.00, 2.00};

    // Get the number of stocks in the array
    int num_stocks = sizeof(stocks) / sizeof(stocks[0]);

    // Sort the stocks by their prices
    qsort(stocks, num_stocks, sizeof(stock_t), compare_stocks);

    // Print the stock market tracker
    print_stock_market_tracker(stocks, num_stocks);

    return 0;
}