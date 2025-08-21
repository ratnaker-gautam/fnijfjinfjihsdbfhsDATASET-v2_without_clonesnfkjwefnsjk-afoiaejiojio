//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of stocks to track
#define NUM_STOCKS 5

// Define the structure of a stock
typedef struct {
    char *name;
    double price;
    double change;
} stock;

// Create an array of stocks
stock stocks[NUM_STOCKS] = {
    { "Apple", 120.00, 0.50 },
    { "Microsoft", 90.00, -0.25 },
    { "Amazon", 150.00, 1.00 },
    { "Google", 110.00, 0.75 },
    { "Tesla", 200.00, 2.00 }
};

// Function to print the stock market tracker
void print_stock_market_tracker() {
    printf("Stock Market Tracker\n");
    printf("---------------------\n");
    for (int i = 0; i < NUM_STOCKS; i++) {
        printf("%s: $%.2f (%.2f%%)\n", stocks[i].name, stocks[i].price, stocks[i].change);
    }
}

// Function to update the stock prices
void update_stock_prices() {
    // Seed the random number generator
    srand(time(NULL));

    // Update the stock prices
    for (int i = 0; i < NUM_STOCKS; i++) {
        // Generate a random change in price
        double change = (rand() % 100) / 100.00;

        // Update the stock price
        stocks[i].price += change;
    }
}

// Main function
int main() {
    // Print the initial stock market tracker
    print_stock_market_tracker();

    // Update the stock prices
    update_stock_prices();

    // Print the updated stock market tracker
    print_stock_market_tracker();

    return 0;
}