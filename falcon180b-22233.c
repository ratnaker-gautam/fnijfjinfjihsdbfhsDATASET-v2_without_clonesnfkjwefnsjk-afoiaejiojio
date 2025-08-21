//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 20
#define MAX_SYMBOL_LEN 10
#define MAX_PRICE_LEN 10
#define MAX_VOLUME_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    char price[MAX_PRICE_LEN];
    char volume[MAX_VOLUME_LEN];
    time_t timestamp;
} Stock;

typedef struct {
    Stock stocks[MAX_STOCKS];
    int num_stocks;
} StockTracker;

void init_stock_tracker(StockTracker* tracker) {
    memset(tracker, 0, sizeof(StockTracker));
}

int add_stock(StockTracker* tracker, const char* name, const char* symbol, const char* price, const char* volume) {
    if (tracker->num_stocks >= MAX_STOCKS) {
        return -1;
    }

    Stock stock;
    strncpy(stock.name, name, MAX_NAME_LEN);
    strncpy(stock.symbol, symbol, MAX_SYMBOL_LEN);
    strncpy(stock.price, price, MAX_PRICE_LEN);
    strncpy(stock.volume, volume, MAX_VOLUME_LEN);
    stock.timestamp = time(NULL);

    tracker->stocks[tracker->num_stocks] = stock;
    tracker->num_stocks++;

    return 0;
}

int main() {
    StockTracker tracker;
    init_stock_tracker(&tracker);

    add_stock(&tracker, "Apple", "AAPL", "125.56", "10000");
    add_stock(&tracker, "Microsoft", "MSFT", "110.12", "5000");
    add_stock(&tracker, "Amazon", "AMZN", "957.95", "2000");

    printf("Stock Tracker:\n");
    for (int i = 0; i < tracker.num_stocks; i++) {
        printf("Name: %s\nSymbol: %s\nPrice: %s\nVolume: %s\nTimestamp: %s\n\n",
               tracker.stocks[i].name, tracker.stocks[i].symbol, tracker.stocks[i].price, tracker.stocks[i].volume, ctime(&tracker.stocks[i].timestamp));
    }

    return 0;
}