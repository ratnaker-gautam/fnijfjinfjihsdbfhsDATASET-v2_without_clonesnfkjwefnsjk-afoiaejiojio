//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 100
#define NAME_LENGTH 30

typedef struct {
    char name[NAME_LENGTH];
    float price;
    float changePercent;
    time_t lastUpdated;
} Stock;

void displayStock(Stock stock) {
    printf("Stock Name: %s\n", stock.name);
    printf("Current Price: $%.2f\n", stock.price);
    printf("Percentage Change: %.2f%%\n", stock.changePercent);
    printf("Last Updated: %s", ctime(&stock.lastUpdated));
    printf("------------------------------------\n");
}

void sortStocks(Stock stocks[], int count) {
    for(int i = 0; i < count - 1; i++) {
        for(int j = 0; j < count - i - 1; j++) {
            if(stocks[j].price < stocks[j + 1].price) {
                Stock temp = stocks[j];
                stocks[j] = stocks[j + 1];
                stocks[j + 1] = temp;
            }
        }
    }
}

void fetchStockData(Stock *stock) {
    // Simulating data fetch
    stock->price = (float)(rand() % 10000) / 100;
    stock->changePercent = ((float)(rand() % 2000) / 100 - 10); // Random change between -10% to +10%
    time(&stock->lastUpdated);
}

void updateStock(Stock *stock) {
    fetchStockData(stock);
}

void printAllStocks(Stock stocks[], int count) {
    for(int i = 0; i < count; i++) {
        displayStock(stocks[i]);
    }
}

int main() {
    srand(time(NULL)); // Seed for random generation
    Stock stocks[MAX_STOCKS] = {
        {"AAPL", 0, 0, 0},
        {"GOOGL", 0, 0, 0},
        {"AMZN", 0, 0, 0},
        {"MSFT", 0, 0, 0},
        {"TSLA", 0, 0, 0},
        {"FB", 0, 0, 0},
        {"NFLX", 0, 0, 0},
        {"NVDA", 0, 0, 0},
        {"BRK.A", 0, 0, 0},
        {"JPM", 0, 0, 0}
    };

    int stockCount = 10;
    for(int i = 0; i < stockCount; i++) {
        updateStock(&stocks[i]);
    }

    printf("Stocks before sorting:\n");
    printAllStocks(stocks, stockCount);

    sortStocks(stocks, stockCount);
    
    printf("Stocks after sorting by price (descending):\n");
    printAllStocks(stocks, stockCount);

    // Simulate continuous update every 5 seconds
    for (;;) {
        printf("Updating stock data...\n");
        for(int i = 0; i < stockCount; i++) {
            updateStock(&stocks[i]);
        }
        sortStocks(stocks, stockCount);
        printAllStocks(stocks, stockCount);
        printf("Next update in 5 seconds...\n");
        sleep(5);
    }

    return 0; // Return success
}