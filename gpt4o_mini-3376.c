//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 100
#define SYMBOL_LEN 6
#define NAME_LEN 30

typedef struct {
    char symbol[SYMBOL_LEN];
    char name[NAME_LEN];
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

void addStock(StockMarket *market, const char *symbol, const char *name, float price, float change) {
    if (market->count < MAX_STOCKS) {
        strcpy(market->stocks[market->count].symbol, symbol);
        strcpy(market->stocks[market->count].name, name);
        market->stocks[market->count].price = price;
        market->stocks[market->count].change = change;
        market->count++;
    } else {
        printf("Market is full! Cannot add more stocks.\n");
    }
}

void displayStocks(const StockMarket *market) {
    printf("\nCurrent Stock Market Overview:\n");
    printf("------------------------------------------------\n");
    printf("%-7s %-30s %-10s %-10s\n", "Symbol", "Name", "Price", "Change");
    printf("------------------------------------------------\n");
    
    for (int i = 0; i < market->count; i++) {
        printf("%-7s %-30s $%9.2f %9.2f%%\n",
               market->stocks[i].symbol,
               market->stocks[i].name,
               market->stocks[i].price,
               market->stocks[i].change);
    }
    printf("------------------------------------------------\n");
}

void updateStockPrice(StockMarket *market, const char *symbol, float newPrice) {
    for (int i = 0; i < market->count; i++) {
        if (strcmp(market->stocks[i].symbol, symbol) == 0) {
            market->stocks[i].change = ((newPrice - market->stocks[i].price) / market->stocks[i].price) * 100;
            market->stocks[i].price = newPrice;
            printf("Updated %s to new price: $%.2f\n", symbol, newPrice);
            return;
        }
    }
    printf("Stock with symbol %s not found!\n", symbol);
}

void simulateMarketFluctuations(StockMarket *market) {
    srand(time(NULL));
    for (int i = 0; i < market->count; i++) {
        float fluctuation = ((rand() % 200) - 100) / 100.0; // +/- 1.00
        updateStockPrice(market, market->stocks[i].symbol, market->stocks[i].price + fluctuation);
    }
}

int main() {
    StockMarket market;
    initializeMarket(&market);

    // Adding stocks to the market
    addStock(&market, "AAPL", "Apple Inc.", 145.32, 0.0);
    addStock(&market, "GOOG", "Alphabet Inc.", 2735.55, 0.0);
    addStock(&market, "AMZN", "Amazon.com Inc.", 3342.88, 0.0);
    addStock(&market, "TSLA", "Tesla Inc.", 694.78, 0.0);
    addStock(&market, "MSFT", "Microsoft Corp.", 299.35, 0.0);

    // Display initial stocks
    displayStocks(&market);

    // Simulate market fluctuations
    printf("\nSimulating market fluctuations...\n");
    simulateMarketFluctuations(&market);
    
    // Display updated stocks
    displayStocks(&market);

    return 0;
}