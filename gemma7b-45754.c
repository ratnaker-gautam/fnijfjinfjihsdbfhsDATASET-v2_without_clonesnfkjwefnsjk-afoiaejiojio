//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: visionary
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
    double volatility;
} Stock;

Stock stocks[MAX_STOCK_NUM] = {
    {"Apple", 150.0, 145.0, 5.0, 10.0},
    {"Microsoft", 220.0, 215.0, 5.0, 8.0},
    {"Amazon", 200.0, 190.0, 10.0, 12.0},
    {"Tesla", 120.0, 110.0, 10.0, 8.0},
    {"Google", 180.0, 175.0, 5.0, 10.0},
    {"Facebook", 160.0, 155.0, 5.0, 9.0},
    {"Oracle", 240.0, 235.0, 5.0, 11.0},
    {"IBM", 260.0, 250.0, 10.0, 12.0},
    {"Intel", 130.0, 125.0, 5.0, 8.0},
    {"Johnson & Johnson", 190.0, 185.0, 5.0, 9.0}
};

void updateStockPrices()
{
    for (int i = 0; i < MAX_STOCK_NUM; i++)
    {
        stocks[i].previousPrice = stocks[i].currentPrice;
        stocks[i].currentPrice = rand() % 10 + 100.0;
        stocks[i].change = stocks[i].currentPrice - stocks[i].previousPrice;
        stocks[i].volatility = (stocks[i].change / stocks[i].previousPrice) * 100.0;
    }
}

void displayStockList()
{
    for (int i = 0; i < MAX_STOCK_NUM; i++)
    {
        printf("%s: %.2lf, %.2lf, %.2lf, %.2lf%\n", stocks[i].name, stocks[i].currentPrice, stocks[i].previousPrice, stocks[i].change, stocks[i].volatility);
    }
}

int main()
{
    updateStockPrices();
    displayStockList();

    return 0;
}