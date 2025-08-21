//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

#define NUM_STOCK 10
#define STOCK_NAME_SIZE 20
#define PRICE_PER_SHARE 100

typedef struct Stock
{
    char name[STOCK_NAME_SIZE];
    int currentPrice;
    int previousPrice;
} Stock;

void updateStockPrices(Stock *stocks)
{
    for (int i = 0; i < NUM_STOCK; i++)
    {
        stocks[i].currentPrice = rand() % PRICE_PER_SHARE + 1;
        if (stocks[i].currentPrice > stocks[i].previousPrice)
        {
            printf("%s is going up! Current price: $%d, Previous price: $%d\n", stocks[i].name, stocks[i].currentPrice, stocks[i].previousPrice);
        }
        else if (stocks[i].currentPrice < stocks[i].previousPrice)
        {
            printf("%s is going down! Current price: $%d, Previous price: $%d\n", stocks[i].name, stocks[i].currentPrice, stocks[i].previousPrice);
        }
        else
        {
            printf("%s is stable. Current price: $%d, Previous price: $%d\n", stocks[i].name, stocks[i].currentPrice, stocks[i].previousPrice);
        }
    }
}

int main()
{
    Stock stocks[NUM_STOCK];
    for (int i = 0; i < NUM_STOCK; i++)
    {
        strcpy(stocks[i].name, "Stock #");
        stocks[i].currentPrice = rand() % PRICE_PER_SHARE + 1;
        stocks[i].previousPrice = stocks[i].currentPrice;
    }

    while (1)
    {
        updateStockPrices(stocks);
        sleep(1);
    }

    return 0;
}