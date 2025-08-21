//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX 100

typedef struct Stock
{
    char name[20];
    double currentPrice;
    double previousPrice;
    double change;
    double percentageChange;
} Stock;

void calculateChange(Stock *stock)
{
    stock->change = stock->currentPrice - stock->previousPrice;
    stock->percentageChange = (stock->change / stock->previousPrice) * 100;
}

void displayStock(Stock *stock)
{
    printf("%s: %.2lf, %.2lf, %.2lf, %.2lf%%", stock->name, stock->currentPrice, stock->previousPrice, stock->change, stock->percentageChange);
    printf("\n");
}

int main()
{
    Stock stocks[MAX];

    // Initialize stocks
    for (int i = 0; i < MAX; i++)
    {
        stocks[i].name[0] = '\0';
        stocks[i].currentPrice = 0.0;
        stocks[i].previousPrice = 0.0;
        stocks[i].change = 0.0;
        stocks[i].percentageChange = 0.0;
    }

    // Add some sample stocks
    strcpy(stocks[0].name, "Apple");
    stocks[0].currentPrice = 150.0;
    stocks[0].previousPrice = 140.0;

    strcpy(stocks[1].name, "Microsoft");
    stocks[1].currentPrice = 200.0;
    stocks[1].previousPrice = 190.0;

    strcpy(stocks[2].name, "Amazon");
    stocks[2].currentPrice = 170.0;
    stocks[2].previousPrice = 160.0;

    // Calculate change and percentage change for each stock
    for (int i = 0; i < MAX; i++)
    {
        calculateChange(&stocks[i]);
    }

    // Display stocks
    for (int i = 0; i < MAX; i++)
    {
        displayStock(&stocks[i]);
    }

    return 0;
}