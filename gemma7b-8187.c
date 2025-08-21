//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_Stocks 10

typedef struct Stock
{
    char name[20];
    double currentPrice;
    double previousPrice;
    double change;
    double changePercent;
} Stock;

void calculateStockChanges(Stock *stocks, int numStocks)
{
    for (int i = 0; i < numStocks; i++)
    {
        stocks[i].change = stocks[i].currentPrice - stocks[i].previousPrice;
        stocks[i].changePercent = (stocks[i].change / stocks[i].previousPrice) * 100;
    }
}

void displayStockChanges(Stock *stocks, int numStocks)
{
    for (int i = 0; i < numStocks; i++)
    {
        printf("%s: ", stocks[i].name);
        printf("$%.2lf -> $%.2lf (%.2lf%%)\n", stocks[i].previousPrice, stocks[i].currentPrice, stocks[i].changePercent);
    }
}

int main()
{
    Stock stocks[MAX_Stocks];

    // Initialize the stocks
    for (int i = 0; i < MAX_Stocks; i++)
    {
        strcpy(stocks[i].name, "");
        stocks[i].currentPrice = 0.0;
        stocks[i].previousPrice = 0.0;
        stocks[i].change = 0.0;
        stocks[i].changePercent = 0.0;
    }

    // Calculate the stock changes
    calculateStockChanges(stocks, MAX_Stocks);

    // Display the stock changes
    displayStockChanges(stocks, MAX_Stocks);

    return 0;
}