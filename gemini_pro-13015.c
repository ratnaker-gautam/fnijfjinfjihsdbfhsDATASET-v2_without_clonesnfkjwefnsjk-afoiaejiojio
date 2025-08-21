//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of stocks to track
#define MAX_STOCKS 10

// Define the structure of a stock
typedef struct {
    char name[20];
    double price;
    double change;
} Stock;

// Define the function to print the stock information
void print_stock(Stock stock) {
    printf("%-15s", stock.name);
    printf("$%.2f", stock.price);
    printf(" %.2f\n", stock.change);
}

// Define the function to compare two stocks by name
int compare_stocks(const void *a, const void *b) {
    Stock *stock1 = (Stock *)a;
    Stock *stock2 = (Stock *)b;
    return strcmp(stock1->name, stock2->name);
}

// Define the main function
int main() {
    // Create an array of stocks
    Stock stocks[] = {
        {"AAPL", 120.50, -0.50},
        {"GOOG", 105.75, -1.25},
        {"AMZN", 90.25, -2.50},
        {"MSFT", 85.50, -1.00},
        {"FB", 75.00, -0.75},
        {"NVDA", 60.00, -2.00},
        {"TSLA", 55.75, +1.25},
        {"INTC", 45.25, -0.25},
        {"CSCO", 35.00, -1.50},
        {"ADBE", 30.25, -0.75}
    };

    // Get the number of stocks to track
    int num_stocks = sizeof(stocks) / sizeof(Stock);

    // Sort the stocks by name
    qsort(stocks, num_stocks, sizeof(Stock), compare_stocks);

    // Print the stock information
    printf("Stock Market Tracker\n\n");
    printf("Name        Price  Change\n");
    printf("--------------------------\n");
    for (int i = 0; i < num_stocks; i++) {
        print_stock(stocks[i]);
    }

    return 0;
}