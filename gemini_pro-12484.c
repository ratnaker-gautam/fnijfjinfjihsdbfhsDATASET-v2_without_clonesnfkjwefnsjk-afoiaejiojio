//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the structure of a stock
typedef struct {
    char *symbol;
    double price;
    double change;
} Stock;

// Create an array of stocks
Stock stocks[] = {
    {"AAPL", 120.00, 0.00},
    {"GOOG", 900.00, 0.00},
    {"AMZN", 1800.00, 0.00},
    {"FB", 150.00, 0.00},
    {"TSLA", 700.00, 0.00}
};

// Get the number of stocks in the array
int num_stocks = sizeof(stocks) / sizeof(Stock);

// Print the stock information
void print_stocks() {
    for (int i = 0; i < num_stocks; i++) {
        printf("%s: $%.2f (%.2f%%)\n", stocks[i].symbol, stocks[i].price, stocks[i].change);
    }
}

// Update the stock prices
void update_stocks() {
    for (int i = 0; i < num_stocks; i++) {
        // Generate a random change in price
        double change = (rand() % 100 - 50) / 100.0;

        // Update the stock price
        stocks[i].price += stocks[i].price * change;

        // Update the stock change
        stocks[i].change = change * 100.0;
    }
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Print the initial stock information
    printf("Initial stock prices:\n");
    print_stocks();

    // Update the stock prices 10 times
    for (int i = 0; i < 10; i++) {
        update_stocks();
    }

    // Print the updated stock information
    printf("\nUpdated stock prices:\n");
    print_stocks();

    return 0;
}