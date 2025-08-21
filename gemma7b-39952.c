//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCK 10

typedef struct Stock
{
    char name[20];
    float currentPrice;
    int quantity;
} Stock;

void updateStock(Stock *stock, float newPrice)
{
    stock->currentPrice = newPrice;
}

void displayStock(Stock *stock)
{
    printf("Name: %s\n", stock->name);
    printf("Current Price: %.2f\n", stock->currentPrice);
    printf("Quantity: %d\n", stock->quantity);
    printf("\n");
}

int main()
{
    Stock stocks[MAX_STOCK];

    // Initialize stocks
    for (int i = 0; i < MAX_STOCK; i++)
    {
        stocks[i].name[0] = '\0';
        stocks[i].currentPrice = 0.0f;
        stocks[i].quantity = 0;
    }

    // Add some sample stocks
    strcpy(stocks[0].name, "Apple");
    updateStock(&stocks[0], 120.0f);
    stocks[0].quantity = 100;

    strcpy(stocks[1].name, "Microsoft");
    updateStock(&stocks[1], 200.0f);
    stocks[1].quantity = 50;

    strcpy(stocks[2].name, "Amazon");
    updateStock(&stocks[2], 180.0f);
    stocks[2].quantity = 200;

    // Display all stocks
    for (int i = 0; i < MAX_STOCK; i++)
    {
        if (stocks[i].name[0] != '\0')
        {
            displayStock(&stocks[i]);
        }
    }

    return 0;
}