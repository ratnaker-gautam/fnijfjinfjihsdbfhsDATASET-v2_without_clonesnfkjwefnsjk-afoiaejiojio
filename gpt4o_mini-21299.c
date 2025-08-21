//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_STOCKS 100
#define MAX_SYMBOL_LENGTH 10
#define MAX_NAME_LENGTH 50

typedef struct {
    char symbol[MAX_SYMBOL_LENGTH];
    char name[MAX_NAME_LENGTH];
    float price;
    float change; // Percentage change
} Stock;

Stock stocks[MAX_STOCKS];
int stockCount = 0;

void addStock(char *symbol, char *name, float price) {
    if (stockCount >= MAX_STOCKS) {
        printf("Max stock limit reached!\n");
        return;
    }
    strcpy(stocks[stockCount].symbol, symbol);
    strcpy(stocks[stockCount].name, name);
    stocks[stockCount].price = price;
    stocks[stockCount].change = 0.0;
    stockCount++;
}

void updatePrice(char *symbol, float newPrice) {
    for (int i = 0; i < stockCount; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            stocks[i].change = ((newPrice - stocks[i].price) / stocks[i].price) * 100.0;
            stocks[i].price = newPrice;
            printf("Updated %s (%s): new price = %.2f, change = %.2f%%\n", stocks[i].name, stocks[i].symbol, newPrice, stocks[i].change);
            return;
        }
    }
    printf("Stock symbol %s not found!\n", symbol);
}

void displayStocks() {
    printf("\nCurrent Stock Prices:\n");
    printf("----------------------------------------------------------------\n");
    printf("%-10s %-30s %-10s %-10s\n", "Symbol", "Name", "Price", "Change");
    printf("----------------------------------------------------------------\n");
    for (int i = 0; i < stockCount; i++) {
        printf("%-10s %-30s $%-9.2f %+8.2f%%\n", stocks[i].symbol, stocks[i].name, stocks[i].price, stocks[i].change);
    }
    printf("----------------------------------------------------------------\n");
}

void simulateMarket() {
    char *symbols[] = {"AAPL", "GOOG", "AMZN", "MSFT", "TSLA"};
    char *names[] = {
        "Apple Inc.",
        "Alphabet Inc.",
        "Amazon.com Inc.",
        "Microsoft Corp.",
        "Tesla Inc."
    };

    for (int i = 0; i < 5; i++) {
        float initialPrice = (rand() % 10000) / 100.0; // Price between 0.00 and 100.00
        addStock(symbols[i], names[i], initialPrice);
    }
}

void marketTick() {
    for (int i = 0; i < stockCount; i++) {
        float fluctuation = ((float)(rand() % 200) - 100) / 100.0; // Random change between -1.00 and 1.00
        updatePrice(stocks[i].symbol, stocks[i].price * (1 + fluctuation / 100.0));
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    simulateMarket();

    while (1) {
        displayStocks();
        marketTick();
        sleep(5); // Wait for 5 seconds before the next market tick
    }

    return 0;
}