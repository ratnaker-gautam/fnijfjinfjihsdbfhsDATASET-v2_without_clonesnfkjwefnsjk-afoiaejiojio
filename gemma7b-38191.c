//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCK_NUM 10

typedef struct Stock
{
    char name[20];
    double currentPrice;
    double previousPrice;
    double change;
    double changePercentage;
} Stock;

void calculateChangePercentage(Stock *stock)
{
    if (stock->previousPrice != 0)
    {
        stock->changePercentage = (stock->currentPrice - stock->previousPrice) / stock->previousPrice * 100.0;
    }
    else
    {
        stock->changePercentage = 0.0;
    }
}

int main()
{
    Stock stocks[MAX_STOCK_NUM];

    for (int i = 0; i < MAX_STOCK_NUM; i++)
    {
        stocks[i].name[0] = '\0';
        stocks[i].currentPrice = 0.0;
        stocks[i].previousPrice = 0.0;
        stocks[i].change = 0.0;
        stocks[i].changePercentage = 0.0;
    }

    // Add some sample data
    strcpy(stocks[0].name, "Apple");
    stocks[0].currentPrice = 150.0;
    stocks[0].previousPrice = 140.0;

    strcpy(stocks[1].name, "Microsoft");
    stocks[1].currentPrice = 200.0;
    stocks[1].previousPrice = 190.0;

    strcpy(stocks[2].name, "Amazon");
    stocks[2].currentPrice = 120.0;
    stocks[2].previousPrice = 110.0;

    for (int i = 0; i < MAX_STOCK_NUM; i++)
    {
        calculateChangePercentage(&stocks[i]);
    }

    // Print the results
    for (int i = 0; i < MAX_STOCK_NUM; i++)
    {
        printf("%s: $%.2lf, Change: %.2lf (%%.2lf%%)\n", stocks[i].name, stocks[i].currentPrice, stocks[i].change, stocks[i].changePercentage);
    }

    return 0;
}