//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STOCK_NUM 10

typedef struct Stock
{
    char name[20];
    double price;
    double change;
    double previous_price;
} Stock;

Stock stocks[MAX_STOCK_NUM];

void initializeStocks()
{
    for (int i = 0; i < MAX_STOCK_NUM; i++)
    {
        stocks[i].name[0] = '\0';
        stocks[i].price = 0.0;
        stocks[i].change = 0.0;
        stocks[i].previous_price = 0.0;
    }
}

void updateStockPrices()
{
    for (int i = 0; i < MAX_STOCK_NUM; i++)
    {
        stocks[i].previous_price = stocks[i].price;
        stocks[i].change = (rand() % 5 - 2) / 10.0;
        stocks[i].price += stocks[i].change;
    }
}

void displayStockList()
{
    for (int i = 0; i < MAX_STOCK_NUM; i++)
    {
        printf("%s: $%.2lf (%+.2lf)\n", stocks[i].name, stocks[i].price, stocks[i].change);
    }
}

int main()
{
    initializeStocks();

    for (int i = 0; i < 10; i++)
    {
        updateStockPrices();
        displayStockList();
        sleep(1);
    }

    return 0;
}