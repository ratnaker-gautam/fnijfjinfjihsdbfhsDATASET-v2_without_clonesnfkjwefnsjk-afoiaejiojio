//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_Stocks 10

typedef struct Stock {
    char name[20];
    double currentPrice;
    double previousPrice;
    double change;
    double percentageChange;
} Stock;

Stock stocks[MAX_Stocks];

void calculateStockChanges(void) {
    for (int i = 0; i < MAX_Stocks; i++) {
        stocks[i].change = stocks[i].currentPrice - stocks[i].previousPrice;
        stocks[i].percentageChange = (stocks[i].change / stocks[i].previousPrice) * 100;
    }
}

void displayStockList(void) {
    printf("------------------------ Stock List ---------------------\n");
    for (int i = 0; i < MAX_Stocks; i++) {
        printf("Stock Name: %s\n", stocks[i].name);
        printf("Current Price: %.2lf\n", stocks[i].currentPrice);
        printf("Previous Price: %.2lf\n", stocks[i].previousPrice);
        printf("Change: %.2lf\n", stocks[i].change);
        printf("Percentage Change: %.2lf%\n", stocks[i].percentageChange);
        printf("\n");
    }
}

int main() {
    // Initialize the stock array
    for (int i = 0; i < MAX_Stocks; i++) {
        stocks[i].name[0] = '\0';
        stocks[i].currentPrice = 0.0;
        stocks[i].previousPrice = 0.0;
        stocks[i].change = 0.0;
        stocks[i].percentageChange = 0.0;
    }

    // Calculate stock changes
    calculateStockChanges();

    // Display the stock list
    displayStockList();

    return 0;
}