//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 100

typedef struct {
    char symbol[10];
    char companyName[50];
    float price;
    float change;
    float percentChange;
} Stock;

typedef struct {
    Stock stocks[MAX_STOCKS];
    int stockCount;
} StockMarket;

void initializeMarket(StockMarket *market) {
    market->stockCount = 0;
}

void addStock(StockMarket *market, const char *symbol, const char *companyName, float price, float change) {
    if (market->stockCount < MAX_STOCKS) {
        strncpy(market->stocks[market->stockCount].symbol, symbol, sizeof(market->stocks[market->stockCount].symbol) - 1);
        strncpy(market->stocks[market->stockCount].companyName, companyName, sizeof(market->stocks[market->stockCount].companyName) - 1);
        market->stocks[market->stockCount].price = price;
        market->stocks[market->stockCount].change = change;
        market->stocks[market->stockCount].percentChange = (change / (price - change)) * 100;
        
        market->stockCount++;
    } else {
        printf("Stock market is full, cannot add more stocks!\n");
    }
}

void displayStock(const Stock *stock) {
    printf("Symbol: %s\tCompany: %s\tPrice: %.2f\tChange: %.2f\t%% Change: %.2f\n",
           stock->symbol, stock->companyName, stock->price, stock->change, stock->percentChange);
}

void displayMarket(const StockMarket *market) {
    printf("Current Stock Market Status:\n");
    printf("-------------------------------------------------------------------\n");
    for (int i = 0; i < market->stockCount; i++) {
        displayStock(&market->stocks[i]);
    }
    printf("-------------------------------------------------------------------\n");
}

void updateStock(StockMarket *market, const char *symbol, float newPrice) {
    for (int i = 0; i < market->stockCount; i++) {
        if (strcmp(market->stocks[i].symbol, symbol) == 0) {
            float oldPrice = market->stocks[i].price;
            market->stocks[i].change = newPrice - oldPrice;
            market->stocks[i].percentChange = (market->stocks[i].change / oldPrice) * 100;
            market->stocks[i].price = newPrice;
            printf("Updated stock %s with new price %.2f\n", symbol, newPrice);
            return;
        }
    }
    printf("Stock with symbol %s not found in market!\n", symbol);
}

void simulateMarketChanges(StockMarket *market) {
    srand(time(NULL));
    for (int i = 0; i < market->stockCount; i++) {
        float randomChange = ((rand() % 200) - 100) / 100.0; // Random change between -1.00 to +1.00
        updateStock(market, market->stocks[i].symbol, market->stocks[i].price + randomChange);
    }
}

int main() {
    StockMarket market;
    initializeMarket(&market);

    addStock(&market, "AAPL", "Apple Inc.", 150.00, 0.00);
    addStock(&market, "GOOGL", "Alphabet Inc.", 2800.00, 0.00);
    addStock(&market, "AMZN", "Amazon.com Inc.", 3400.00, 0.00);
    addStock(&market, "MSFT", "Microsoft Corporation", 299.00, 0.00);

    displayMarket(&market);

    for (int i = 0; i < 5; i++) {
        printf("Simulating market changes...\n");
        simulateMarketChanges(&market);
        displayMarket(&market);
        sleep(1); // Simulate a delay for next market update
    }

    return 0;
}