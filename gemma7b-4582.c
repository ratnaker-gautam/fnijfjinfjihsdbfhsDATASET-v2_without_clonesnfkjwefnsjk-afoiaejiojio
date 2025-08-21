//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STOCK_NUMBER 10
#define MAX_STOCK_PRICE 1000

typedef struct Stock
{
    char name[20];
    int currentPrice;
    int previousPrice;
    int change;
} Stock;

Stock stocks[MAX_STOCK_NUMBER];

void initializeStocks()
{
    for (int i = 0; i < MAX_STOCK_NUMBER; i++)
    {
        stocks[i].name[0] = '\0';
        stocks[i].currentPrice = 0;
        stocks[i].previousPrice = 0;
        stocks[i].change = 0;
    }
}

void updateStockPrices()
{
    for (int i = 0; i < MAX_STOCK_NUMBER; i++)
    {
        stocks[i].previousPrice = stocks[i].currentPrice;
        stocks[i].currentPrice = rand() % MAX_STOCK_PRICE;
        stocks[i].change = stocks[i].currentPrice - stocks[i].previousPrice;
    }
}

void displayStocks()
{
    for (int i = 0; i < MAX_STOCK_NUMBER; i++)
    {
        printf("%s: $%d, Change: %d%\n", stocks[i].name, stocks[i].currentPrice, stocks[i].change);
    }
}

int main()
{
    initializeStocks();
    updateStockPrices();
    displayStocks();

    return 0;
}