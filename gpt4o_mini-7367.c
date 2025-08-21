//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_STOCKS 100
#define MAX_NAME_LENGTH 30
#define MAX_TICKER_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    char ticker[MAX_TICKER_LENGTH];
    float price;
    float change; // Change in price
    float volume; // Volume traded
} Stock;

void initializeStock(Stock *stock, const char *name, const char *ticker) {
    strncpy(stock->name, name, MAX_NAME_LENGTH);
    strncpy(stock->ticker, ticker, MAX_TICKER_LENGTH);
    stock->price = (float)(rand() % 1000) / 10; // Random price from 0.0 to 100.0
    stock->change = (float)(rand() % 201 - 100) / 100; // Change can be -1.0 to +1.0
    stock->volume = (float)(rand() % 10000 + 100); // Random volume from 100 to 10000
}

void displayStock(const Stock *stock) {
    printf("Stock Name: %-20s Ticker: %-8s Price: $%-7.2f Change: $%-7.2f Volume: %-10.0f\n",
           stock->name, stock->ticker, stock->price, stock->change, stock->volume);
}

void fetchStockMarketData(Stock *stocks, int count) {
    for (int i = 0; i < count; i++) {
        // Simulating price updates and volume changes
        stocks[i].price += stocks[i].change; 
        stocks[i].volume += (float)(rand() % 100 + 1); // simulate volume growth
        stocks[i].change = (float)(rand() % 201 - 100) / 100; // new change
    }
}

int main() {
    srand(time(NULL));
    Stock stocks[MAX_STOCKS];
    
    // Let's add some fictional stocks
    initializeStock(&stocks[0], "TechnoWidgets Inc", "TWID");
    initializeStock(&stocks[1], "Quantum Dynamics", "QDY");
    initializeStock(&stocks[2], "Virtual Reality Corp", "VIRC");
    initializeStock(&stocks[3], "Galactic Enterprises", "GALE");
    initializeStock(&stocks[4], "Sustainable Futures", "SUST");
    
    int stockCount = 5; // We have 5 stocks for this demo
    
    while (1) {
        printf("\n********** Stock Market Tracker **********\n");
        
        // Fetch and display updated stock data
        fetchStockMarketData(stocks, stockCount);
        
        for (int i = 0; i < stockCount; i++) {
            displayStock(&stocks[i]);
        }

        printf("*******************************************\n");
        printf("Press Ctrl+C to exit...\n");
        sleep(5); // Sleep for 5 seconds before next update
    }

    return 0;
}