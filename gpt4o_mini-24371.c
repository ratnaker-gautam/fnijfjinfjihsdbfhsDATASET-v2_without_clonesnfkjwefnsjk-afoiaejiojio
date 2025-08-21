//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 100
#define STOCK_NAME_LENGTH 50

typedef struct {
    char name[STOCK_NAME_LENGTH];
    float price;
    float change;
} Stock;

void initializeStock(Stock *stock, const char *name, float price) {
    strncpy(stock->name, name, STOCK_NAME_LENGTH - 1);
    stock->name[STOCK_NAME_LENGTH - 1] = '\0'; // Ensure null termination
    stock->price = price;
    stock->change = 0.0;
}

void displayStock(const Stock *stock) {
    printf("Stock: %s | Price: %.2f | Change: %.2f%%\n", stock->name, stock->price, stock->change);
}

void updateStockPrice(Stock *stock) {
    float fluctuation = ((rand() % 100) / 100.0f) - 0.5f; // Generate -0.5 to +0.5 fluctuation
    float newPrice = stock->price * (1 + fluctuation / 100);
    
    // Calculate percentage change
    stock->change = ((newPrice - stock->price) / stock->price) * 100;
    stock->price = newPrice;
}

void simulateMarket(Stock stocks[], int numStocks, int durationInSeconds) {
    time_t startTime = time(NULL);
    while (difftime(time(NULL), startTime) < durationInSeconds) {
        for (int i = 0; i < numStocks; i++) {
            updateStockPrice(&stocks[i]);
            displayStock(&stocks[i]);
        }
        printf("\n----- Market Update -----\n\n");
        sleep(1); // Refresh the prices every second
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    Stock stocks[MAX_STOCKS];
    int numStocks = 5; // Number of stocks to track

    // Initializing stocks
    initializeStock(&stocks[0], "AAPL", 150.00);
    initializeStock(&stocks[1], "GOOGL", 2800.00);
    initializeStock(&stocks[2], "AMZN", 3400.00);
    initializeStock(&stocks[3], "TSLA", 700.00);
    initializeStock(&stocks[4], "MSFT", 300.00);

    printf("Stock Market Tracker\n");
    printf("=====================\n");
    
    // Start simulating market for 20 seconds
    simulateMarket(stocks, numStocks, 20);
    
    printf("Market simulation ended. Thank you for using the Stock Market Tracker!\n");

    return 0;
}