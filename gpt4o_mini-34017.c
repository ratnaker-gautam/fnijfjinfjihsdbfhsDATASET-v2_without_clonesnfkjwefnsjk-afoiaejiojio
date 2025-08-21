//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 50
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
    float change;
} Stock;

void initializeStocks(Stock stocks[], int count) {
    const char* stockNames[] = {
        "AAPL", "GOOGL", "AMZN", "MSFT", "FB", "TSLA", 
        "NFLX", "BRK.B", "NVDA", "V", "PYPL", "ADBE", 
        "NFLX", "CMCSA", "INTC", "CSCO", "PEP", "CSX", 
        "T", "KO", "XOM", "JNJ", "UNH", "HD", "VZ", 
        "NKE", "MRK", "PFE", "AVGO", "ABT", "CRM"
    };

    srand(time(NULL)); // Seed the random number generator

    for (int i = 0; i < count; i++) {
        strncpy(stocks[i].name, stockNames[i % (sizeof(stockNames) / sizeof(stockNames[0]))], MAX_NAME_LENGTH);
        stocks[i].price = rand() % 1000 + (rand() % 100) / 100.0; // Random price between 0 and 1000
        stocks[i].change = ((rand() % 200) - 100) / 100.0; // Random change between -1.00 and 1.00
    }
}

void printStocks(const Stock stocks[], int count) {
    printf("Surprise! Here are the latest stock prices:\n");
    printf("------------------------------------------------\n");
    printf("%-10s | Price     | Change\n", "Stock");
    printf("------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-10s | $%.2f    | %.2f%%\n", stocks[i].name, stocks[i].price, stocks[i].change);
    }
    printf("------------------------------------------------\n");
}

void updateStockPrices(Stock stocks[], int count) {
    for (int i = 0; i < count; i++) {
        float changePercentage = ((rand() % 200) - 100) / 100.0; // Random change between -1.00 and 1.00
        stocks[i].price += stocks[i].price * (changePercentage / 100.0);
        stocks[i].change = changePercentage; // Update the change
    }
}

int main() {
    Stock stocks[MAX_STOCKS];
    int stockCount = 30; // Limit to 30 stocks for demonstration

    initializeStocks(stocks, stockCount); // Initialize stocks with random prices and changes

    while (1) {
        printStocks(stocks, stockCount);
        printf("------------------------------------------------\n");
        printf("Updating stock prices...\n");
        updateStockPrices(stocks, stockCount); // Update stock prices
        sleep(3); // Wait for 3 seconds before refreshing
    }

    return 0;
}