//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100

typedef struct {
    char symbol[10];
    char name[50];
    float price;
    int shares_available;
} Stock;

typedef struct {
    Stock stocks[MAX_STOCKS];
    int stock_count;
} StockMarket;

void initialize_market(StockMarket *market) {
    market->stock_count = 0;
}

void add_stock(StockMarket *market, const char *symbol, const char *name, float price, int shares_available) {
    if (market->stock_count >= MAX_STOCKS) {
        fprintf(stderr, "Stock market is full. Cannot add more stocks.\n");
        return;
    }
    Stock *new_stock = &market->stocks[market->stock_count++];
    strncpy(new_stock->symbol, symbol, sizeof(new_stock->symbol) - 1);
    strncpy(new_stock->name, name, sizeof(new_stock->name) - 1);
    new_stock->price = price;
    new_stock->shares_available = shares_available;
}

void update_stock_price(StockMarket *market, const char *symbol, float new_price) {
    for (int i = 0; i < market->stock_count; i++) {
        if (strcmp(market->stocks[i].symbol, symbol) == 0) {
            market->stocks[i].price = new_price;
            printf("Updated %s price to %.2f\n", symbol, new_price);
            return;
        }
    }
    fprintf(stderr, "Stock with symbol %s not found.\n", symbol);
}

void buy_stock(StockMarket *market, const char *symbol, int shares) {
    for (int i = 0; i < market->stock_count; i++) {
        if (strcmp(market->stocks[i].symbol, symbol) == 0) {
            if (market->stocks[i].shares_available >= shares) {
                market->stocks[i].shares_available -= shares;
                printf("Bought %d shares of %s\n", shares, symbol);
                return;
            } else {
                fprintf(stderr, "Not enough shares available for %s. Available: %d\n", symbol, market->stocks[i].shares_available);
                return;
            }
        }
    }
    fprintf(stderr, "Stock with symbol %s not found.\n", symbol);
}

void sell_stock(StockMarket *market, const char *symbol, int shares) {
    for (int i = 0; i < market->stock_count; i++) {
        if (strcmp(market->stocks[i].symbol, symbol) == 0) {
            market->stocks[i].shares_available += shares;
            printf("Sold %d shares of %s\n", shares, symbol);
            return;
        }
    }
    fprintf(stderr, "Stock with symbol %s not found.\n", symbol);
}

void display_stocks(const StockMarket *market) {
    printf("\nCurrent Stock Market:\n");
    printf("------------------------------------------\n");
    printf("%-10s | %-30s | %-10s | %-15s\n", "Symbol", "Name", "Price", "Shares Available");
    printf("------------------------------------------\n");

    for (int i = 0; i < market->stock_count; i++) {
        printf("%-10s | %-30s | $%-9.2f | %-15d\n",
               market->stocks[i].symbol,
               market->stocks[i].name,
               market->stocks[i].price,
               market->stocks[i].shares_available);
    }
    printf("------------------------------------------\n");
}

int main() {
    StockMarket market;
    initialize_market(&market);

    add_stock(&market, "AAPL", "Apple Inc.", 150.00, 1000);
    add_stock(&market, "TSLA", "Tesla Inc.", 700.00, 500);
    add_stock(&market, "GOOGL", "Alphabet Inc.", 2800.00, 300);

    display_stocks(&market);

    update_stock_price(&market, "AAPL", 155.00);
    display_stocks(&market);

    buy_stock(&market, "TSLA", 50);
    display_stocks(&market);

    sell_stock(&market, "GOOGL", 30);
    display_stocks(&market);

    return 0;
}