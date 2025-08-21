//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_COMPANIES 10
#define SYMBOL_LENGTH 10
#define NAME_LENGTH 50

typedef struct {
    char symbol[SYMBOL_LENGTH];
    char name[NAME_LENGTH];
    float price;
    float change;
} Stock;

void initializeStock(Stock *stock, const char *symbol, const char *name, float price) {
    strncpy(stock->symbol, symbol, SYMBOL_LENGTH);
    strncpy(stock->name, name, NAME_LENGTH);
    stock->price = price;
    stock->change = 0.0;
}

void displayStock(const Stock *stock) {
    printf("Symbol: %s | Company: %s | Price: %.2f | Change: %.2f%%\n", 
           stock->symbol, stock->name, stock->price, stock->change);
}

void updateStockPrice(Stock *stock, float newPrice) {
    stock->change = ((newPrice - stock->price) / stock->price) * 100;
    stock->price = newPrice;
}

void randomStockPriceUpdate(Stock *stock) {
    float fluctuation = ((float)rand() / RAND_MAX) * 2.0 - 1.0; // Random fluctuation between -1 and +1
    updateStockPrice(stock, stock->price + fluctuation);
}

void showAllStocks(Stock stocks[], int count) {
    printf("\n--- Stock Market Tracker ---\n");
    for (int i = 0; i < count; i++) {
        displayStock(&stocks[i]);
    }
    printf("-----------------------------\n");
}

void simulateMarket(Stock *stocks, int count, int iterations, int delay) {
    for (int i = 0; i < iterations; i++) {
        for (int j = 0; j < count; j++) {
            randomStockPriceUpdate(&stocks[j]);
        }
        showAllStocks(stocks, count);
        sleep(delay);
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    Stock stocks[MAX_COMPANIES];
    int companyCount = 5;

    // Initialize stocks
    initializeStock(&stocks[0], "AAPL", "Apple Inc.", 150.00);
    initializeStock(&stocks[1], "MSFT", "Microsoft Corp.", 280.00);
    initializeStock(&stocks[2], "TSLA", "Tesla Inc.", 700.00);
    initializeStock(&stocks[3], "GOOGL", "Alphabet Inc.", 2800.00);
    initializeStock(&stocks[4], "AMZN", "Amazon.com Inc.", 3300.00);

    // Simulate the stock market for 10 iterations with a 2-second delay
    simulateMarket(stocks, companyCount, 10, 2);

    return 0;
}