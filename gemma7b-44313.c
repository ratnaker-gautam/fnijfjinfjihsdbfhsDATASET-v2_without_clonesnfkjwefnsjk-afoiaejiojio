//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_STOCK_NUM 10
#define MAX_STOCK_NAME_LEN 20

typedef struct Stock
{
    char name[MAX_STOCK_NAME_LEN];
    double price;
    double change;
    double previous_price;
} Stock;

void update_stock_prices(Stock *stocks)
{
    // Simulate getting stock prices from a web service
    for (int i = 0; i < MAX_STOCK_NUM; i++)
    {
        stocks[i].price = rand() % 1000;
        stocks[i].change = (rand() % 2 - 1) / 100.0;
    }
}

void calculate_stock_changes(Stock *stocks)
{
    for (int i = 0; i < MAX_STOCK_NUM; i++)
    {
        stocks[i].previous_price = stocks[i].price;
        stocks[i].change = (stocks[i].price - stocks[i].previous_price) / stocks[i].previous_price * 100.0;
    }
}

void display_stock_changes(Stock *stocks)
{
    for (int i = 0; i < MAX_STOCK_NUM; i++)
    {
        printf("%s: %.2f%% change\n", stocks[i].name, stocks[i].change);
    }
}

int main()
{
    Stock stocks[MAX_STOCK_NUM];

    // Initialize stocks
    for (int i = 0; i < MAX_STOCK_NUM; i++)
    {
        strcpy(stocks[i].name, "Stock name");
        stocks[i].price = 0.0;
        stocks[i].change = 0.0;
        stocks[i].previous_price = 0.0;
    }

    // Update stock prices
    update_stock_prices(stocks);

    // Calculate stock changes
    calculate_stock_changes(stocks);

    // Display stock changes
    display_stock_changes(stocks);

    return 0;
}