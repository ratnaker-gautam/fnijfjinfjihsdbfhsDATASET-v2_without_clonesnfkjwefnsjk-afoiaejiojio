//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_COMPANIES 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char ticker[MAX_NAME_LENGTH];
    float currentPrice;
    float previousPrice;
    int sharesOutstanding;
} Stock;

typedef struct {
    Stock stocks[MAX_COMPANIES];
    int count;
} StockMarket;

void initializeMarket(StockMarket* market) {
    market->count = 0;
}

void addStock(StockMarket* market, const char* name, const char* ticker, float price, int shares) {
    if (market->count >= MAX_COMPANIES) {
        printf("Market is full! Cannot add more stocks.\n");
        return;
    }
    Stock* newStock = &market->stocks[market->count++];
    strncpy(newStock->name, name, MAX_NAME_LENGTH);
    strncpy(newStock->ticker, ticker, MAX_NAME_LENGTH);
    newStock->currentPrice = price;
    newStock->previousPrice = price; // Initialize as current price
    newStock->sharesOutstanding = shares;
}

void updateStockPrice(StockMarket* market, const char* ticker, float newPrice) {
    for (int i = 0; i < market->count; i++) {
        if (strcmp(market->stocks[i].ticker, ticker) == 0) {
            market->stocks[i].previousPrice = market->stocks[i].currentPrice;
            market->stocks[i].currentPrice = newPrice;
            return;
        }
    }
    printf("Stock with ticker %s not found!\n", ticker);
}

void displayStocks(StockMarket* market) {
    printf("\nCurrent Stock Prices:\n");
    printf("--------------------------------------------------\n");
    printf("| %-20s | %-10s | %-10s | %-10s |\n", "Company", "Ticker", "Price", "Change");
    printf("--------------------------------------------------\n");
    for (int i = 0; i < market->count; i++) {
        float change = (market->stocks[i].currentPrice - market->stocks[i].previousPrice);
        printf("| %-20s | %-10s | $%-9.2f | $%-9.2f |\n", 
               market->stocks[i].name, 
               market->stocks[i].ticker, 
               market->stocks[i].currentPrice, 
               change);
    }
    printf("--------------------------------------------------\n");
}

void simulateMarketFluctuations(StockMarket* market) {
    srand(time(NULL)); // Seed the random number generator
    for (int i = 0; i < market->count; i++) {
        float fluctuation = ((float)(rand() % 200) - 100) / 100.0; // Fluctuation between -1.0 and 1.0
        updateStockPrice(market, market->stocks[i].ticker, market->stocks[i].currentPrice + fluctuation);
    }
}

int main() {
    StockMarket market;
    initializeMarket(&market);

    // Adding stocks to the market
    addStock(&market, "Apple Inc.", "AAPL", 150.00, 1670000000);
    addStock(&market, "Tesla, Inc.", "TSLA", 700.00, 1000000000);
    addStock(&market, "Amazon.com, Inc.", "AMZN", 3400.00, 500000000);
    addStock(&market, "Microsoft Corporation", "MSFT", 295.00, 750000000);
    
    // Displaying initial stocks
    displayStocks(&market);

    // Simulating market fluctuations
    printf("Simulating market fluctuations...\n");
    simulateMarketFluctuations(&market);

    // Display stocks after fluctuations
    displayStocks(&market);

    return 0;
}