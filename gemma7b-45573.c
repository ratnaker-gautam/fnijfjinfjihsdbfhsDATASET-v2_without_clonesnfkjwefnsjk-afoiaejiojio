//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

typedef struct Stock
{
    char name[20];
    int price;
    int quantity;
} Stock;

void updateStock(Stock *stock, int newPrice)
{
    stock->price = newPrice;
}

int main()
{
    Stock stocks[MAX];

    // Initialize the array of stocks
    for (int i = 0; i < MAX; i++)
    {
        stocks[i].name[0] = '\0';
        stocks[i].price = 0;
        stocks[i].quantity = 0;
    }

    // Add some sample stocks
    strcpy(stocks[0].name, "Apple");
    stocks[0].price = 100;
    stocks[0].quantity = 100;

    strcpy(stocks[1].name, "Microsoft");
    stocks[1].price = 80;
    stocks[1].quantity = 50;

    strcpy(stocks[2].name, "Google");
    stocks[2].price = 90;
    stocks[2].quantity = 20;

    // Print the list of stocks
    for (int i = 0; i < MAX; i++)
    {
        if (stocks[i].name[0] != '\0')
        {
            printf("%s: %d, %d\n", stocks[i].name, stocks[i].price, stocks[i].quantity);
        }
    }

    // Update the price of Apple
    updateStock(&stocks[0], 105);

    // Print the updated list of stocks
    for (int i = 0; i < MAX; i++)
    {
        if (stocks[i].name[0] != '\0')
        {
            printf("%s: %d, %d\n", stocks[i].name, stocks[i].price, stocks[i].quantity);
        }
    }

    return 0;
}