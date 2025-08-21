//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100
#define MAX_SYMBOL_LENGTH 10

typedef struct {
    char symbol[MAX_SYMBOL_LENGTH];
    float price;
    int quantity;
} Stock;

typedef struct {
    Stock stocks[MAX_STOCKS];
    int stock_count;
} StockMarket;

void initialize_market(StockMarket *market) {
    market->stock_count = 0;
}

void add_stock(StockMarket *market, const char *symbol, float price, int quantity) {
    if (market->stock_count < MAX_STOCKS) {
        strncpy(market->stocks[market->stock_count].symbol, symbol, MAX_SYMBOL_LENGTH);
        market->stocks[market->stock_count].price = price;
        market->stocks[market->stock_count].quantity = quantity;
        market->stock_count++;
    } else {
        printf("Cannot add stock. Market is full.\n");
    }
}

void display_stocks(const StockMarket *market) {
    printf("\nCurrent Stocks in Market:\n");
    printf("%-10s %-10s %-10s\n", "Symbol", "Price", "Quantity");
    printf("------------------------------------\n");
    for (int i = 0; i < market->stock_count; i++) {
        printf("%-10s %-10.2f %-10d\n", market->stocks[i].symbol, market->stocks[i].price, market->stocks[i].quantity);
    }
    printf("------------------------------------\n");
}

void update_stock_price(StockMarket *market, const char *symbol, float new_price) {
    for (int i = 0; i < market->stock_count; i++) {
        if (strcmp(market->stocks[i].symbol, symbol) == 0) {
            market->stocks[i].price = new_price;
            printf("Updated %s price to %.2f.\n", symbol, new_price);
            return;
        }
    }
    printf("Stock symbol %s not found.\n", symbol);
}

void purchase_stock(StockMarket *market, const char *symbol, int quantity) {
    for (int i = 0; i < market->stock_count; i++) {
        if (strcmp(market->stocks[i].symbol, symbol) == 0) {
            market->stocks[i].quantity += quantity;
            printf("Purchased %d shares of %s.\n", quantity, symbol);
            return;
        }
    }
    printf("Stock symbol %s not found.\n", symbol);
}

void sell_stock(StockMarket *market, const char *symbol, int quantity) {
    for (int i = 0; i < market->stock_count; i++) {
        if (strcmp(market->stocks[i].symbol, symbol) == 0) {
            if (market->stocks[i].quantity >= quantity) {
                market->stocks[i].quantity -= quantity;
                printf("Sold %d shares of %s.\n", quantity, symbol);
                return;
            } else {
                printf("Not enough shares to sell for %s.\n", symbol);
                return;
            }
        }
    }
    printf("Stock symbol %s not found.\n", symbol);
}

void market_summary(const StockMarket *market) {
    float total_value = 0.0;
    for (int i = 0; i < market->stock_count; i++) {
        total_value += market->stocks[i].price * market->stocks[i].quantity;
    }
    printf("Total market value: %.2f\n", total_value);
}

int main() {
    StockMarket market;
    initialize_market(&market);

    add_stock(&market, "AAPL", 150.25, 20);
    add_stock(&market, "GOOGL", 2800.50, 10);
    add_stock(&market, "AMZN", 3400.15, 5);
    
    display_stocks(&market);
    
    update_stock_price(&market, "AAPL", 155.00);
    purchase_stock(&market, "GOOGL", 2);
    sell_stock(&market, "AMZN", 1);
    sell_stock(&market, "TSLA", 2); // not found

    display_stocks(&market);
    market_summary(&market);
    
    return 0;
}