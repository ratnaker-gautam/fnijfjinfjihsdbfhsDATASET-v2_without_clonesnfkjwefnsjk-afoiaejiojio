//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_Stocks 10

typedef struct Stock
{
    char name[20];
    double currentPrice;
    double previousPrice;
    double change;
    double percentageChange;
} Stock;

Stock stocks[MAX_Stocks];

void calculateStockChange(Stock *stock)
{
    stock->change = stock->currentPrice - stock->previousPrice;
    stock->percentageChange = (stock->change / stock->previousPrice) * 100;
}

void displayStockInfo(Stock *stock)
{
    printf("Name: %s\n", stock->name);
    printf("Current Price: %.2lf\n", stock->currentPrice);
    printf("Previous Price: %.2lf\n", stock->previousPrice);
    printf("Change: %.2lf\n", stock->change);
    printf("Percentage Change: %.2lf%%\n", stock->percentageChange);
}

int main()
{
    // Initialize the stocks
    for (int i = 0; i < MAX_Stocks; i++)
    {
        stocks[i].name[0] = '\0';
        stocks[i].currentPrice = 0.0;
        stocks[i].previousPrice = 0.0;
        stocks[i].change = 0.0;
        stocks[i].percentageChange = 0.0;
    }

    // Calculate the stock changes
    calculateStockChange(&stocks[0]);
    calculateStockChange(&stocks[1]);

    // Display the stock information
    displayStockInfo(&stocks[0]);
    displayStockInfo(&stocks[1]);

    return 0;
}