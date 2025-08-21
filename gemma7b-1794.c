//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STOCK 10

struct Stock
{
    char name[20];
    double price;
    double change;
    double volume;
};

void updateStock(struct Stock *stock)
{
    // Simulate stock price change
    stock->price = rand() % 10 + 100.0;

    // Calculate percentage change
    stock->change = (stock->price - stock->price) / stock->price * 100.0;

    // Update volume
    stock->volume = rand() % 10000 + 10000;
}

int main()
{
    struct Stock stocks[MAX_STOCK];

    // Initialize stocks
    for (int i = 0; i < MAX_STOCK; i++)
    {
        stocks[i].name[0] = '\0';
        stocks[i].price = 0.0;
        stocks[i].change = 0.0;
        stocks[i].volume = 0.0;
    }

    // Update stock prices
    for (int i = 0; i < MAX_STOCK; i++)
    {
        updateStock(&stocks[i]);
    }

    // Print stock information
    for (int i = 0; i < MAX_STOCK; i++)
    {
        printf("Name: %s\n", stocks[i].name);
        printf("Price: %.2lf\n", stocks[i].price);
        printf("Change: %.2lf%\n", stocks[i].change);
        printf("Volume: %d\n", stocks[i].volume);
        printf("\n");
    }

    return 0;
}