//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100
#define MAX_NAME_LENGTH 50
#define MAX_WATCHLIST 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
    float change;
} Stock;

typedef struct {
    Stock stocks[MAX_STOCKS];
    int count;
} StockMarket;

typedef struct {
    Stock *watchlist[MAX_WATCHLIST];
    int count;
} Watchlist;

// Function Prototypes
void initStockMarket(StockMarket *market);
void addStock(StockMarket *market, const char *name, float price, float change);
void updateStockPrice(StockMarket *market, const char *name, float newPrice, float newChange);
void displayStocks(StockMarket *market);
void initWatchlist(Watchlist *watchlist);
void addToWatchlist(Watchlist *watchlist, Stock *stock);
void displayWatchlist(Watchlist *watchlist);
Stock* findStock(StockMarket *market, const char *name);

int main() {
    StockMarket market;
    Watchlist watchlist;
    initStockMarket(&market);
    initWatchlist(&watchlist);

    // Adding some stocks to the market
    addStock(&market, "AAPL", 150.10, 1.5);
    addStock(&market, "GOOGL", 2800.50, -20.0);
    addStock(&market, "AMZN", 3400.80, 10.0);
    
    // Updating a stock price
    updateStockPrice(&market, "AAPL", 152.30, 2.2);
    updateStockPrice(&market, "AMZN", 3380.00, -20.8);

    // Display all stocks in the market
    printf("\nStock Market Overview:\n");
    displayStocks(&market);

    // Add stocks to the watchlist
    addToWatchlist(&watchlist, findStock(&market, "AAPL"));
    addToWatchlist(&watchlist, findStock(&market, "GOOGL"));

    // Display watchlist
    printf("\nYour Watchlist:\n");
    displayWatchlist(&watchlist);

    return 0;
}

void initStockMarket(StockMarket *market) {
    market->count = 0;
}

void addStock(StockMarket *market, const char *name, float price, float change) {
    if (market->count < MAX_STOCKS) {
        Stock newStock;
        strncpy(newStock.name, name, MAX_NAME_LENGTH);
        newStock.price = price;
        newStock.change = change;
        market->stocks[market->count++] = newStock;
    } else {
        printf("Error: Stock market is full.\n");
    }
}

void updateStockPrice(StockMarket *market, const char *name, float newPrice, float newChange) {
    Stock *stock = findStock(market, name);
    if (stock) {
        stock->price = newPrice;
        stock->change = newChange;
    } else {
        printf("Error: Stock not found.\n");
    }
}

void displayStocks(StockMarket *market) {
    for (int i = 0; i < market->count; i++) {
        printf("Stock: %s, Price: $%.2f, Change: %.2f%%\n", 
               market->stocks[i].name, 
               market->stocks[i].price, 
               market->stocks[i].change);
    }
}

void initWatchlist(Watchlist *watchlist) {
    watchlist->count = 0;
}

void addToWatchlist(Watchlist *watchlist, Stock *stock) {
    if (watchlist->count < MAX_WATCHLIST) {
        watchlist->watchlist[watchlist->count++] = stock;
    } else {
        printf("Error: Watchlist is full.\n");
    }
}

void displayWatchlist(Watchlist *watchlist) {
    for (int i = 0; i < watchlist->count; i++) {
        printf("Watchlist Stock: %s\n", watchlist->watchlist[i]->name);
    }
}

Stock* findStock(StockMarket *market, const char *name) {
    for (int i = 0; i < market->count; i++) {
        if (strcmp(market->stocks[i].name, name) == 0) {
            return &market->stocks[i];
        }
    }
    return NULL;
}