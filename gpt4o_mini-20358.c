//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[10];
    float price;
    float change;
} Stock;

typedef struct {
    Stock stocks[MAX_STOCKS];
    int count;
} StockMarket;

void initializeMarket(StockMarket *market) {
    market->count = 0;
}

void addStock(StockMarket *market, const char *name, const char *symbol, float price) {
    if (market->count < MAX_STOCKS) {
        strncpy(market->stocks[market->count].name, name, MAX_NAME_LEN);
        strncpy(market->stocks[market->count].symbol, symbol, 10);
        market->stocks[market->count].price = price;
        market->stocks[market->count].change = 0.0f; // Change percentage will be updated randomly
        market->count++;
    } else {
        printf("Market full! Cannot add more stocks.\n");
    }
}

void updateStockPrice(StockMarket *market) {
    for (int i = 0; i < market->count; ++i) {
        float changePercentage = ((rand() % 100) - 50) / 100.0; // Random change between -0.50 to +0.49
        market->stocks[i].change = changePercentage * 100; // Convert to percentage
        market->stocks[i].price += market->stocks[i].price * changePercentage; // Update price
        if (market->stocks[i].price < 0) market->stocks[i].price = 0; // Prevent negative price
    }
}

void displayMarket(const StockMarket *market) {
    printf("Stock Market Tracker\n");
    printf("---------------------\n");
    printf("%-25s %-10s %-10s %-15s\n", "Company Name", "Symbol", "Price", "Change (%)");
    printf("-------------------------------------------\n");
    for (int i = 0; i < market->count; ++i) {
        printf("%-25s %-10s $%-9.2f %-14.2f\n", 
                market->stocks[i].name, 
                market->stocks[i].symbol, 
                market->stocks[i].price, 
                market->stocks[i].change);
    }
    printf("\n");
}

void simulateMarket(StockMarket *market) {
    for (int i = 0; i < 5; ++i) { // Simulate for 5 updates
        printf("Update %d:\n", i + 1);
        updateStockPrice(market);
        displayMarket(market);
        sleep(2); // Sleep for 2 seconds to mimic time passage
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    StockMarket market;
    initializeMarket(&market);
    
    // Adding some stocks to the market
    addStock(&market, "Company A", "CMA", 100.00);
    addStock(&market, "Company B", "CMB", 200.00);
    addStock(&market, "Company C", "CMC", 150.50);
    addStock(&market, "Company D", "CMD", 75.75);
    addStock(&market, "Company E", "CME", 120.00);
    
    // Simulate the stock market
    simulateMarket(&market);
    
    return 0;
}