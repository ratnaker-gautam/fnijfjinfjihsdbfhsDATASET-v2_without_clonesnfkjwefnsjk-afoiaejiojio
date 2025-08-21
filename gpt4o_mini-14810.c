//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 10
#define MAX_NAME_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    float price;
    float change;
} Stock;

void generateRandomStockData(Stock *stock) {
    // Generate a random stock price and change
    stock->price = (float)(rand() % 10000) / 100; // Price between 0.00 and 100.00
    stock->change = (float)(rand() % 200 - 100) / 100; // Change between -1.00 and 1.00
}

void printStock(Stock stock) {
    printf("%s: $%.2f (Change: %.2f%%)\n", stock.name, stock.price, stock.change);
}

void printStockMarket(Stock stocks[], int count) {
    printf("=== STOCK MARKET TRACKER ===\n");
    for (int i = 0; i < count; i++) {
        printStock(stocks[i]);
    }
    printf("============================\n");
}

void updateStocks(Stock stocks[], int count) {
    for (int i = 0; i < count; i++) {
        // Randomly generate new stock data to simulate market changes
        generateRandomStockData(&stocks[i]);
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    Stock stocks[MAX_STOCKS] = {
        {"AAPL", 0.0, 0.0},
        {"GOOGL", 0.0, 0.0},
        {"TSLA", 0.0, 0.0},
        {"AMZN", 0.0, 0.0},
        {"MSFT", 0.0, 0.0},
        {"FB", 0.0, 0.0},
        {"NFLX", 0.0, 0.0},
        {"DIS", 0.0, 0.0},
        {"AMD", 0.0, 0.0},
        {"NVDA", 0.0, 0.0}
    };

    int count = MAX_STOCKS;

    // Initial stock data generation
    for (int i = 0; i < count; i++) {
        generateRandomStockData(&stocks[i]);
    }

    // Simulate stock market changes every second for 10 seconds.
    for (int i = 0; i < 10; i++) {
        printf("\n=== TIME %d ===\n", i + 1);
        printStockMarket(stocks, count);
        sleep(1); // Wait for 1 second to simulate real-time tracking
        updateStocks(stocks, count);
    }

    printf("\n=== FINAL STOCK MARKET STATUS ===\n");
    printStockMarket(stocks, count);
    
    printf("Shocking events have doubled the volatility!\n");

    return 0;
}