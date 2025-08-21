//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
    int quantity;
} Stock;

typedef struct {
    Stock stocks[MAX_STOCKS];
    int count;
} StockMarket;

void initializeMarket(StockMarket *market) {
    market->count = 0;
}

void addStock(StockMarket *market, const char *name, float price, int quantity) {
    if (market->count < MAX_STOCKS) {
        strncpy(market->stocks[market->count].name, name, MAX_NAME_LENGTH);
        market->stocks[market->count].price = price;
        market->stocks[market->count].quantity = quantity;
        market->count++;
    } else {
        printf("Unable to add stock. Maximum limit reached.\n");
    }
}

void updateStockPrice(StockMarket *market, const char *name, float newPrice) {
    for (int i = 0; i < market->count; i++) {
        if (strcmp(market->stocks[i].name, name) == 0) {
            market->stocks[i].price = newPrice;
            printf("Updated %s price to %.2f\n", name, newPrice);
            return;
        }
    }
    printf("Stock %s not found.\n", name);
}

void viewStocks(const StockMarket *market) {
    printf("\nCurrent Stock Market:\n");
    printf("%-20s %-10s %-10s\n", "Stock Name", "Price", "Quantity");
    printf("---------------------------------------\n");
    for (int i = 0; i < market->count; i++) {
        printf("%-20s $%-9.2f %d\n", market->stocks[i].name, market->stocks[i].price, market->stocks[i].quantity);
    }
    printf("---------------------------------------\n");
}

void freeMarket(StockMarket *market) {
    // In this example, we don't have dynamic allocations. 
    // This function is reserved for future enhancements.
}

int main() {
    StockMarket market;
    initializeMarket(&market);

    addStock(&market, "AAPL", 150.25f, 100);
    addStock(&market, "GOOGL", 2800.99f, 50);
    addStock(&market, "TSLA", 700.00f, 30);

    viewStocks(&market);

    updateStockPrice(&market, "AAPL", 152.30f);
    updateStockPrice(&market, "MSFT", 300.00f); // Trying to update a stock that doesn't exist

    viewStocks(&market);

    freeMarket(&market);
    
    return 0;
}