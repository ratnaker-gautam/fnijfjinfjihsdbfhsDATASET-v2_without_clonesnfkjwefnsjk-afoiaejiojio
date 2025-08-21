//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_Stocks 10

typedef struct Stock
{
    char name[20];
    double currentPrice;
    double previousPrice;
    double change;
    double percentageChange;
} Stock;

void calculateStockChanges(Stock *stocks, int numStocks)
{
    for (int i = 0; i < numStocks; i++)
    {
        stocks[i].change = stocks[i].currentPrice - stocks[i].previousPrice;
        stocks[i].percentageChange = (stocks[i].change / stocks[i].previousPrice) * 100;
    }
}

int main()
{
    Stock stocks[MAX_Stocks];

    // Initialize stocks
    for (int i = 0; i < MAX_Stocks; i++)
    {
        strcpy(stocks[i].name, "");
        stocks[i].currentPrice = 0.0;
        stocks[i].previousPrice = 0.0;
        stocks[i].change = 0.0;
        stocks[i].percentageChange = 0.0;
    }

    // Get the current time
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);

    // Calculate stock changes
    calculateStockChanges(stocks, MAX_Stocks);

    // Print the stock changes
    for (int i = 0; i < MAX_Stocks; i++)
    {
        printf("%s: %.2f%% (%.2f)\n", stocks[i].name, stocks[i].percentageChange, stocks[i].change);
    }

    return 0;
}