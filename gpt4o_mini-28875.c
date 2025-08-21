//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 100
#define STOCK_NAME_LENGTH 30

typedef struct {
    char name[STOCK_NAME_LENGTH];
    float price;
    float change;
} Stock;

typedef struct {
    Stock stocks[MAX_STOCKS];
    int count;
} StockTracker;

void initializeTracker(StockTracker *tracker) {
    tracker->count = 0;
}

void addStock(StockTracker *tracker, const char *name, float price) {
    if (tracker->count >= MAX_STOCKS) {
        printf("Error: Cannot add more stocks. Maximum limit reached.\n");
        return;
    }
    strncpy(tracker->stocks[tracker->count].name, name, STOCK_NAME_LENGTH);
    tracker->stocks[tracker->count].price = price;
    tracker->stocks[tracker->count].change = 0.0;
    tracker->count++;
}

void updateStockPrice(StockTracker *tracker, const char *name, float newPrice) {
    for (int i = 0; i < tracker->count; i++) {
        if (strcmp(tracker->stocks[i].name, name) == 0) {
            tracker->stocks[i].change = newPrice - tracker->stocks[i].price;
            tracker->stocks[i].price = newPrice;
            return;
        }
    }
    printf("Error: Stock with name %s not found.\n", name);
}

void displayStocks(const StockTracker *tracker) {
    printf("Stock Market Tracker\n");
    printf("---------------------\n");
    for (int i = 0; i < tracker->count; i++) {
        printf("Stock Name: %s\n", tracker->stocks[i].name);
        printf("Current Price: %.2f\n", tracker->stocks[i].price);
        printf("Change: %.2f\n", tracker->stocks[i].change);
        printf("---------------------\n");
    }
}

void simulateMarketFluctuations(StockTracker *tracker) {
    srand(time(NULL));
    for (int i = 0; i < tracker->count; i++) {
        float fluctuation = ((rand() % 1000) - 500) / 1000.0; // Simulating a price change between -0.5 and +0.5
        updateStockPrice(tracker, tracker->stocks[i].name, tracker->stocks[i].price + fluctuation);
    }
}

int main() {
    StockTracker tracker;
    initializeTracker(&tracker);
    
    addStock(&tracker, "AAPL", 150.00);
    addStock(&tracker, "GOOGL", 2800.00);
    addStock(&tracker, "AMZN", 3500.00);
    addStock(&tracker, "TSLA", 700.00);
    
    printf("Initial Stocks:\n");
    displayStocks(&tracker);

    // Simulate market fluctuations
    for (int i = 0; i < 5; i++) {
        printf("\nSimulating market fluctuations, iteration %d:\n", i + 1);
        simulateMarketFluctuations(&tracker);
        displayStocks(&tracker);
    }

    return 0;
}