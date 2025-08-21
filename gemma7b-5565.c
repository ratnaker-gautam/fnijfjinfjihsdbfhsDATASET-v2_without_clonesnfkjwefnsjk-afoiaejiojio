//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

typedef struct Stock
{
    char name[20];
    int currentPrice;
    int previousPrice;
    double change;
    double percentageChange;
} Stock;

Stock stocks[MAX];

void initializeStocks()
{
    for (int i = 0; i < MAX; i++)
    {
        stocks[i].name[0] = '\0';
        stocks[i].currentPrice = 0;
        stocks[i].previousPrice = 0;
        stocks[i].change = 0.0;
        stocks[i].percentageChange = 0.0;
    }
}

void updateStocks()
{
    for (int i = 0; i < MAX; i++)
    {
        printf("Enter the name of the stock: ");
        scanf("%s", stocks[i].name);

        printf("Enter the current price of the stock: ");
        scanf("%d", &stocks[i].currentPrice);

        stocks[i].previousPrice = stocks[i].currentPrice;

        stocks[i].change = (stocks[i].currentPrice - stocks[i].previousPrice) * 100.0 / stocks[i].previousPrice;

        stocks[i].percentageChange = (stocks[i].change / 100.0) * 100.0;
    }
}

void displayStocks()
{
    for (int i = 0; i < MAX; i++)
    {
        printf("Name: %s\n", stocks[i].name);
        printf("Current Price: %d\n", stocks[i].currentPrice);
        printf("Previous Price: %d\n", stocks[i].previousPrice);
        printf("Change: %.2lf%\n", stocks[i].change);
        printf("Percentage Change: %.2lf%\n", stocks[i].percentageChange);
        printf("\n");
    }
}

int main()
{
    initializeStocks();
    updateStocks();
    displayStocks();

    return 0;
}