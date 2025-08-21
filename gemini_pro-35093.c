//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Stock market data structure
typedef struct stock {
    char *symbol;
    double price;
    double change;
    double volume;
} stock_t;

// Array of stocks
static stock_t stocks[] = {
    { "AAPL", 150.00, 1.00, 1000000 },
    { "GOOG", 1200.00, 2.00, 500000 },
    { "MSFT", 250.00, 0.50, 1000000 },
    { "AMZN", 3000.00, 3.00, 500000 },
    { "FB", 200.00, 1.00, 1000000 },
};

// Number of stocks
static const int num_stocks = sizeof(stocks) / sizeof(stocks[0]);

// Initialize the stock market
void init_market() {
    // Seed the random number generator
    srand(time(NULL));

    // Initialize the stock prices
    for (int i = 0; i < num_stocks; i++) {
        stocks[i].price = (rand() % 1000) + 100.00;
    }
}

// Update the stock market
void update_market() {
    // Update the stock prices
    for (int i = 0; i < num_stocks; i++) {
        // Randomly change the stock price
        double change = (rand() % 10) + 1.00;
        if (rand() % 2 == 0) {
            stocks[i].price += change;
        } else {
            stocks[i].price -= change;
        }

        // Update the stock change
        stocks[i].change = stocks[i].price - stocks[i].price;

        // Update the stock volume
        stocks[i].volume = (rand() % 1000000) + 100000.00;
    }
}

// Print the stock market
void print_market() {
    // Print the header
    printf("===============================================================================\n");
    printf("| Symbol | Price | Change | Volume |\n");
    printf("===============================================================================\n");

    // Print the stocks
    for (int i = 0; i < num_stocks; i++) {
        printf("| %s | %.2f | %.2f | %d |\n", stocks[i].symbol, stocks[i].price, stocks[i].change, stocks[i].volume);
    }

    // Print the footer
    printf("===============================================================================\n");
}

// Main function
int main() {
    // Initialize the stock market
    init_market();

    // Run the stock market simulation
    while (1) {
        // Update the stock market
        update_market();

        // Print the stock market
        print_market();

        // Sleep for 1 second
        sleep(1);
    }

    return 0;
}