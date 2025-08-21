//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a stock
typedef struct Stock {
    char *name;
    char *symbol;
    double price;
    double change;
} Stock;

// Function to compare two stocks by price
int compare_stocks_by_price(const void *a, const void *b) {
    Stock *stock1 = (Stock *)a;
    Stock *stock2 = (Stock *)b;
    return stock1->price - stock2->price;
}

// Function to print a stock
void print_stock(Stock *stock) {
    printf("%s (%s): $%.2f (%.2f%%)\n", stock->name, stock->symbol, stock->price, stock->change);
}

// Main function
int main() {
    // Create an array of stocks
    Stock stocks[] = {
        {"Apple", "AAPL", 175.89, 0.53},
        {"Microsoft", "MSFT", 257.81, 0.42},
        {"Amazon", "AMZN", 307.17, 0.25},
        {"Alphabet", "GOOG", 210.47, 0.19},
        {"Tesla", "TSLA", 769.62, 0.32}
    };

    // Get the number of stocks
    int num_stocks = sizeof(stocks) / sizeof(Stock);

    // Sort the stocks by price
    qsort(stocks, num_stocks, sizeof(Stock), compare_stocks_by_price);

    // Print the sorted stocks
    printf("Stocks sorted by price:\n");
    for (int i = 0; i < num_stocks; i++) {
        print_stock(&stocks[i]);
    }

    // Find the stock with the highest price
    Stock *highest_priced_stock = &stocks[num_stocks - 1];

    // Print the stock with the highest price
    printf("\nStock with the highest price:\n");
    print_stock(highest_priced_stock);

    // Find the stock with the lowest price
    Stock *lowest_priced_stock = &stocks[0];

    // Print the stock with the lowest price
    printf("\nStock with the lowest price:\n");
    print_stock(lowest_priced_stock);

    return 0;
}