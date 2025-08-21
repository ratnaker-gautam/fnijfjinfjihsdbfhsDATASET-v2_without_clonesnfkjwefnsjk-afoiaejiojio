//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure to store stock market data
typedef struct StockMarketData
{
    char name[20];
    int currentPrice;
    int previousPrice;
    double change;
} StockMarketData;

// Define a function to calculate the change in a stock's price
double calculateChange(int currentPrice, int previousPrice)
{
    double change = (double)(currentPrice - previousPrice) / previousPrice * 100.0;
    return change;
}

// Define a function to display stock market data
void displayStockMarketData(StockMarketData *data)
{
    printf("%s: %d, %d, %f%%", data->name, data->currentPrice, data->previousPrice, data->change);
    printf("\n");
}

int main()
{
    // Create an array of stock market data
    StockMarketData stocks[] =
    {
        {"Apple", 150, 140, 7.14},
        {"Microsoft", 200, 190, 5.26},
        {"Google", 120, 110, 9.09},
    };

    // Calculate the change in each stock's price
    for (int i = 0; i < 3; i++)
    {
        stocks[i].change = calculateChange(stocks[i].currentPrice, stocks[i].previousPrice);
    }

    // Display the stock market data
    for (int i = 0; i < 3; i++)
    {
        displayStockMarketData(&stocks[i]);
    }

    return 0;
}