//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_Stocks 10

typedef struct Stock {
    char name[20];
    double currentPrice;
    double previousPrice;
    double change;
    double changePercent;
} Stock;

Stock stocks[MAX_Stocks];

void initializeStocks() {
    for (int i = 0; i < MAX_Stocks; i++) {
        stocks[i].name[0] = '\0';
        stocks[i].currentPrice = 0.0;
        stocks[i].previousPrice = 0.0;
        stocks[i].change = 0.0;
        stocks[i].changePercent = 0.0;
    }
}

void updateStock(char *name, double currentPrice) {
    for (int i = 0; i < MAX_Stocks; i++) {
        if (strcmp(stocks[i].name, name) == 0) {
            stocks[i].currentPrice = currentPrice;
            stocks[i].previousPrice = stocks[i].currentPrice;
            stocks[i].change = currentPrice - stocks[i].previousPrice;
            stocks[i].changePercent = (stocks[i].change / stocks[i].previousPrice) * 100.0;
            return;
        }
    }

    // Stock not found, add new stock
    for (int i = 0; i < MAX_Stocks; i++) {
        if (stocks[i].name[0] == '\0') {
            strcpy(stocks[i].name, name);
            stocks[i].currentPrice = currentPrice;
            stocks[i].previousPrice = currentPrice;
            stocks[i].change = 0.0;
            stocks[i].changePercent = 0.0;
            return;
        }
    }

    // No free space for new stock
    printf("Error: No space for new stock.\n");
}

int main() {
    initializeStocks();

    // Update stock prices
    updateStock("Apple", 150.0);
    updateStock("Microsoft", 200.0);
    updateStock("Google", 120.0);

    // Print stock information
    for (int i = 0; i < MAX_Stocks; i++) {
        printf("Name: %s\n", stocks[i].name);
        printf("Current Price: %.2lf\n", stocks[i].currentPrice);
        printf("Previous Price: %.2lf\n", stocks[i].previousPrice);
        printf("Change: %.2lf\n", stocks[i].change);
        printf("Change Percent: %.2lf%%\n", stocks[i].changePercent);
        printf("\n");
    }

    return 0;
}