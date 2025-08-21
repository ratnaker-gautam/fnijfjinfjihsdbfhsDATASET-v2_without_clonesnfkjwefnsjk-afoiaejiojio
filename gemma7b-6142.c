//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCK_NUM 10

typedef struct Stock
{
    char name[20];
    double price;
    int quantity;
} Stock;

Stock stocks[MAX_STOCK_NUM];

void updateStockPrice(char *stockName, double newPrice)
{
    for (int i = 0; i < MAX_STOCK_NUM; i++)
    {
        if (strcmp(stocks[i].name, stockName) == 0)
        {
            stocks[i].price = newPrice;
            break;
        }
    }
}

int main()
{
    // Initialize the stock list
    for (int i = 0; i < MAX_STOCK_NUM; i++)
    {
        stocks[i].name[0] = '\0';
        stocks[i].price = 0.0;
        stocks[i].quantity = 0;
    }

    // Update the price of a stock
    updateStockPrice("Apple", 100.0);

    // Print the updated stock price
    for (int i = 0; i < MAX_STOCK_NUM; i++)
    {
        if (strcmp(stocks[i].name, "Apple") == 0)
        {
            printf("Stock name: %s, Price: %.2lf\n", stocks[i].name, stocks[i].price);
            break;
        }
    }

    return 0;
}