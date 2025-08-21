//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 100
#define SYMBOL_LENGTH 10
#define NAME_LENGTH 50

typedef struct {
    char symbol[SYMBOL_LENGTH];
    char name[NAME_LENGTH];
    float currentPrice;
    float dayChange;
} Stock;

Stock stockMarket[MAX_STOCKS];
int stockCount = 0;

void addStock(char *symbol, char *name, float price, float change) {
    if (stockCount < MAX_STOCKS) {
        strncpy(stockMarket[stockCount].symbol, symbol, SYMBOL_LENGTH);
        strncpy(stockMarket[stockCount].name, name, NAME_LENGTH);
        stockMarket[stockCount].currentPrice = price;
        stockMarket[stockCount].dayChange = change;
        stockCount++;
    } else {
        printf("Stock market is full, cannot add more stocks.\n");
    }
}

void updateStockPrice(char *symbol, float newPrice) {
    for (int i = 0; i < stockCount; i++) {
        if (strcmp(stockMarket[i].symbol, symbol) == 0) {
            stockMarket[i].dayChange = newPrice - stockMarket[i].currentPrice;
            stockMarket[i].currentPrice = newPrice;
            printf("Updated %s to new price: %.2f\n", symbol, newPrice);
            return;
        }
    }
    printf("Stock with symbol %s not found.\n", symbol);
}

void displayStocks() {
    printf("\nCurrent Stock Market:\n");
    printf("%-10s %-50s %-12s %-12s\n", "Symbol", "Name", "Current Price", "Day Change");
    printf("-------------------------------------------------------------\n");
    for (int i = 0; i < stockCount; i++) {
        printf("%-10s %-50s $%-11.2f $%-11.2f\n", stockMarket[i].symbol,
               stockMarket[i].name, stockMarket[i].currentPrice, stockMarket[i].dayChange);
    }
    printf("-------------------------------------------------------------\n");
}

void simulateStockMarket() {
    // Simulate some stock price changes over time
    srand(time(NULL));
    for (int i = 0; i < stockCount; i++) {
        float changePercentage = ((rand() % 100) - 50) / 100.0; // Change between -50% to +50%
        float newPrice = stockMarket[i].currentPrice + (stockMarket[i].currentPrice * changePercentage);
        updateStockPrice(stockMarket[i].symbol, newPrice);
    }
}

int main() {
    addStock("AAPL", "Apple Inc.", 150.00, 0.00);
    addStock("GOOGL", "Alphabet Inc.", 2700.00, 0.00);
    addStock("AMZN", "Amazon.com Inc.", 3400.00, 0.00);
    addStock("TSLA", "Tesla Inc.", 900.00, 0.00);
    addStock("NFLX", "Netflix Inc.", 500.00, 0.00);

    displayStocks();
    
    printf("Simulating stock market changes...\n");
    simulateStockMarket();
    
    displayStocks();
    
    return 0;
}