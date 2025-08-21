//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 100
#define MAX_SYMBOL_LENGTH 10
#define BUFFER_SIZE 256

typedef struct {
    char symbol[MAX_SYMBOL_LENGTH];
    float currentPrice;
    float previousPrice;
    float percentageChange;
} Stock;

void initializeStocks(Stock stocks[], int *stockCount);
void fetchStockPrices(Stock stocks[], int stockCount);
void updatePercentageChanges(Stock stocks[], int stockCount);
void displayStocks(const Stock stocks[], int stockCount);

int main() {
    Stock stocks[MAX_STOCKS];
    int stockCount = 0;

    initializeStocks(stocks, &stockCount);
    
    while (1) {
        fetchStockPrices(stocks, stockCount);
        updatePercentageChanges(stocks, stockCount);
        displayStocks(stocks, stockCount);

        printf("Press 'Enter' to refresh, or type 'exit' to quit: ");
        char input[BUFFER_SIZE];
        fgets(input, BUFFER_SIZE, stdin);
        if (strncmp(input, "exit", 4) == 0) {
            break;
        }
    }

    return 0;
}

void initializeStocks(Stock stocks[], int *stockCount) {
    strcpy(stocks[(*stockCount)++].symbol, "AAPL");
    strcpy(stocks[(*stockCount)++].symbol, "GOOGL");
    strcpy(stocks[(*stockCount)++].symbol, "AMZN");
    strcpy(stocks[(*stockCount)++].symbol, "TSLA");
    strcpy(stocks[(*stockCount)++].symbol, "MSFT");
    
    for (int i = 0; i < *stockCount; i++) {
        stocks[i].currentPrice = 0.0;
        stocks[i].previousPrice = 0.0;
        stocks[i].percentageChange = 0.0;
    }
}

void fetchStockPrices(Stock stocks[], int stockCount) {
    srand(time(NULL));
    
    for (int i = 0; i < stockCount; i++) {
        stocks[i].previousPrice = stocks[i].currentPrice;
        stocks[i].currentPrice = (float)(rand() % 1000) + (rand() % 100) / 100.0; // Simulating price fetch
    }
}

void updatePercentageChanges(Stock stocks[], int stockCount) {
    for (int i = 0; i < stockCount; i++) {
        if (stocks[i].previousPrice != 0.0) {
            stocks[i].percentageChange = ((stocks[i].currentPrice - stocks[i].previousPrice) / stocks[i].previousPrice) * 100.0;
        } else {
            stocks[i].percentageChange = 0.0;
        }
    }
}

void displayStocks(const Stock stocks[], int stockCount) {
    printf("\nStock Market Tracker\n");
    printf("---------------------\n");
    
    for (int i = 0; i < stockCount; i++) {
        printf("Symbol: %s\tCurrent Price: $%.2f\tPrevious Price: $%.2f\tPercentage Change: %.2f%%\n", 
                stocks[i].symbol, stocks[i].currentPrice, stocks[i].previousPrice, stocks[i].percentageChange);
    }
    
    printf("---------------------\n");
}