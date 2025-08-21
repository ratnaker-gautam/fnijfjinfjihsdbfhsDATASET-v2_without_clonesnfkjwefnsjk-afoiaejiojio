//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 100
#define TICKER_LENGTH 10
#define COMPANY_NAME_LENGTH 50

typedef struct {
    char ticker[TICKER_LENGTH];
    char companyName[COMPANY_NAME_LENGTH];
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

void addStock(StockMarket *market, const char *ticker, const char *companyName, float price) {
    if (market->count < MAX_STOCKS) {
        strncpy(market->stocks[market->count].ticker, ticker, TICKER_LENGTH);
        strncpy(market->stocks[market->count].companyName, companyName, COMPANY_NAME_LENGTH);
        market->stocks[market->count].price = price;
        market->stocks[market->count].quantity = 0; // Initially, there are no stocks held
        market->count++;
    } else {
        printf("Unable to add stock. Market is full.\n");
    }
}

void updatePrice(StockMarket *market, const char *ticker, float newPrice) {
    for (int i = 0; i < market->count; i++) {
        if (strcmp(market->stocks[i].ticker, ticker) == 0) {
            market->stocks[i].price = newPrice;
            printf("Updated price of %s to %.2f\n", ticker, newPrice);
            return;
        }
    }
    printf("Stock ticker %s not found.\n", ticker);
}

void buyStock(StockMarket *market, const char *ticker, int quantity) {
    for (int i = 0; i < market->count; i++) {
        if (strcmp(market->stocks[i].ticker, ticker) == 0) {
            market->stocks[i].quantity += quantity;
            printf("Purchased %d shares of %s.\n", quantity, ticker);
            return;
        }
    }
    printf("Stock ticker %s not found.\n", ticker);
}

void sellStock(StockMarket *market, const char *ticker, int quantity) {
    for (int i = 0; i < market->count; i++) {
        if (strcmp(market->stocks[i].ticker, ticker) == 0) {
            if (market->stocks[i].quantity >= quantity) {
                market->stocks[i].quantity -= quantity;
                printf("Sold %d shares of %s.\n", quantity, ticker);
            } else {
                printf("Not enough shares to sell for %s.\n", ticker);
            }
            return;
        }
    }
    printf("Stock ticker %s not found.\n", ticker);
}

void displayMarket(const StockMarket *market) {
    printf("Stock Market Tracker:\n");
    printf("------------------------------------------------\n");
    for (int i = 0; i < market->count; i++) {
        printf("Ticker: %s | Company: %s | Price: %.2f | Quantity: %d\n",
               market->stocks[i].ticker, market->stocks[i].companyName, 
               market->stocks[i].price, market->stocks[i].quantity);
    }
    printf("------------------------------------------------\n");
}

int main() {
    StockMarket market;
    initializeMarket(&market);

    addStock(&market, "AAPL", "Apple Inc.", 150.25);
    addStock(&market, "GOOGL", "Alphabet Inc.", 2750.00);
    addStock(&market, "TSLA", "Tesla, Inc.", 650.12);
    
    displayMarket(&market);
    
    // Simulate price update
    updatePrice(&market, "AAPL", 155.00);
    
    // Simulate buying stocks
    buyStock(&market, "AAPL", 10);
    buyStock(&market, "GOOGL", 5);
    
    // Display market after transactions
    displayMarket(&market);
    
    // Simulate selling stocks
    sellStock(&market, "AAPL", 3);
    sellStock(&market, "TSLA", 2); // This stock should not exist
    
    // Display final market status
    displayMarket(&market);

    return 0;
}