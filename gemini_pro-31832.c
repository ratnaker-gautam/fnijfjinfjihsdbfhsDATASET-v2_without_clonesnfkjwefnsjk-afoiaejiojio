//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the stock market structure
typedef struct {
    char *name;
    double price;
    double change;
} Stock;

// Create an array of stocks
Stock stocks[] = {
    { "Nuka-Cola", 10.00, 0.00 },
    { "Jet", 20.00, 0.00 },
    { "RadAway", 30.00, 0.00 },
    { "Stimpack", 40.00, 0.00 },
    { "Fusion Core", 50.00, 0.00 }
};

// Get a random number between min and max
double get_random_number(double min, double max) {
    return min + (rand() / (RAND_MAX / (max - min)));
}

// Update the stock prices
void update_stock_prices() {
    for (int i = 0; i < 5; i++) {
        stocks[i].change = get_random_number(-0.1, 0.1);
        stocks[i].price += stocks[i].price * stocks[i].change;
    }
}

// Print the stock market report
void print_stock_market_report() {
    printf("=========================================================================================================================================================\n");
    printf("| Name | Price | Change |                                                                                                                               |\n");
    printf("=========================================================================================================================================================\n");
    for (int i = 0; i < 5; i++) {
        printf("| %-15s | %-6.2f | %-6.2f |                                                                                                                               |\n", stocks[i].name, stocks[i].price, stocks[i].change);
    }
    printf("=========================================================================================================================================================\n");
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Update the stock prices
    update_stock_prices();

    // Print the stock market report
    print_stock_market_report();

    return 0;
}