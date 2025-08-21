//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define a structure to store market data
typedef struct MarketData {
    char symbol[20];
    double currentPrice;
    double previousPrice;
    double change;
    double volatility;
} MarketData;

// Create a function to generate random market data
MarketData generateMarketData() {
    MarketData data;

    // Generate a random symbol
    data.symbol[0] = 'A' + rand() % 26;
    data.symbol[1] = rand() % 26 + 'a';

    // Generate a random current price
    data.currentPrice = 100 + rand() % 100;

    // Generate a random previous price
    data.previousPrice = 100 + rand() % 100;

    // Calculate the change
    data.change = (data.currentPrice - data.previousPrice) / data.previousPrice * 100;

    // Calculate the volatility
    data.volatility = rand() % 10 + 1;

    return data;
}

// Main function
int main() {
    // Create a market data structure
    MarketData data = generateMarketData();

    // Print the market data
    printf("Symbol: %s\n", data.symbol);
    printf("Current Price: %.2lf\n", data.currentPrice);
    printf("Previous Price: %.2lf\n", data.previousPrice);
    printf("Change: %.2lf%\n", data.change);
    printf("Volatility: %.1lf\n", data.volatility);

    return 0;
}