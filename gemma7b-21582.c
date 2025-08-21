//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a structure to store stock market data
typedef struct StockMarketData
{
    char name[20];
    double currentPrice;
    double previousPrice;
    double change;
    double percentageChange;
} StockMarketData;

// Function to calculate the percentage change
double calculatePercentageChange(double currentPrice, double previousPrice)
{
    double percentageChange = (currentPrice - previousPrice) / previousPrice * 100.0;
    return percentageChange;
}

// Function to print stock market data
void printStockMarketData(StockMarketData *data)
{
    printf("Name: %s\n", data->name);
    printf("Current Price: %.2lf\n", data->currentPrice);
    printf("Previous Price: %.2lf\n", data->previousPrice);
    printf("Change: %.2lf\n", data->change);
    printf("Percentage Change: %.2lf%%\n", data->percentageChange);
}

int main()
{
    // Create an array of stock market data
    StockMarketData data[3] =
    {
        {"Apple", 150.0, 145.0, 5.0, 3.4},
        {"Microsoft", 200.0, 195.0, 5.0, 2.6},
        {"Amazon", 175.0, 170.0, 5.0, 2.9}
    };

    // Print the stock market data
    for (int i = 0; i < 3; i++)
    {
        printStockMarketData(&data[i]);
        printf("\n");
    }

    return 0;
}