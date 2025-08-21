//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

typedef struct Stock
{
    char name[20];
    int currentPrice;
    int previousPrice;
    int change;
} Stock;

void updateStock(Stock *stock)
{
    printf("Enter the current price of %s: ", stock->name);
    scanf("%d", &stock->currentPrice);

    if (stock->currentPrice > stock->previousPrice)
    {
        stock->change = 1;
    }
    else if (stock->currentPrice < stock->previousPrice)
    {
        stock->change = -1;
    }
    else
    {
        stock->change = 0;
    }

    stock->previousPrice = stock->currentPrice;
}

int main()
{
    Stock stocks[MAX];

    for (int i = 0; i < MAX; i++)
    {
        stocks[i].name[0] = '\0';
        stocks[i].currentPrice = 0;
        stocks[i].previousPrice = 0;
        stocks[i].change = 0;
    }

    int numStocks = 0;

    printf("Enter the number of stocks you want to track: ");
    scanf("%d", &numStocks);

    for (int i = 0; i < numStocks; i++)
    {
        printf("Enter the name of the stock: ");
        scanf("%s", stocks[i].name);

        updateStock(&stocks[i]);
    }

    for (int i = 0; i < numStocks; i++)
    {
        printf("Stock: %s\n", stocks[i].name);
        printf("Current Price: %d\n", stocks[i].currentPrice);
        printf("Previous Price: %d\n", stocks[i].previousPrice);
        printf("Change: %d\n", stocks[i].change);
        printf("\n");
    }

    return 0;
}