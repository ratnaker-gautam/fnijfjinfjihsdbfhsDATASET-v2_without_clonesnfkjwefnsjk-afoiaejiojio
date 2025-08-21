//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

#define MAX_STOCK_NUM 10

typedef struct Stock {
    char name[20];
    int currentPrice;
    int previousPrice;
    int change;
} Stock;

Stock stocks[MAX_STOCK_NUM];

void initializeStocks() {
    for (int i = 0; i < MAX_STOCK_NUM; i++) {
        stocks[i].name[0] = '\0';
        stocks[i].currentPrice = 0;
        stocks[i].previousPrice = 0;
        stocks[i].change = 0;
    }
}

void updateStockPrices() {
    // Simulate random price changes
    for (int i = 0; i < MAX_STOCK_NUM; i++) {
        stocks[i].previousPrice = stocks[i].currentPrice;
        stocks[i].currentPrice = rand() % 100;
        stocks[i].change = stocks[i].currentPrice - stocks[i].previousPrice;
    }
}

void displayStockSummary() {
    printf("----------------------------------------------------------------------------\n");
    printf("   Stock Market Summary\n");
    printf("----------------------------------------------------------------------------\n");
    for (int i = 0; i < MAX_STOCK_NUM; i++) {
        printf("Stock: %s\n", stocks[i].name);
        printf("Current Price: %d\n", stocks[i].currentPrice);
        printf("Previous Price: %d\n", stocks[i].previousPrice);
        printf("Change: %d\n", stocks[i].change);
        printf("----------------------------------------------------------------------------\n");
    }
}

int main() {
    initializeStocks();
    updateStockPrices();
    displayStockSummary();

    return 0;
}