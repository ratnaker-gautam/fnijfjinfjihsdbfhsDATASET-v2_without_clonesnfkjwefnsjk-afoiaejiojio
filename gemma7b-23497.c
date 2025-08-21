//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: scientific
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
    double volatility;
} StockMarketData;

// Function to calculate the volatility of a stock
double calculateVolatility(StockMarketData stock)
{
    double standardDeviation = sqrt(
        (stock.previousPrice - stock.currentPrice) *
        (stock.previousPrice - stock.currentPrice) /
        (double) stock.previousPrice
    );

    return standardDeviation * 100;
}

// Main function
int main()
{
    // Create an array of stock market data
    StockMarketData stocks[3] = {
        {"Apple Inc.", 150.0, 145.0, 5.0, 12.0},
        {"Microsoft Corp.", 200.0, 190.0, 10.0, 15.0},
        {"Amazon Inc.", 120.0, 115.0, 5.0, 10.0}
    };

    // Calculate the volatility for each stock
    for (int i = 0; i < 3; i++)
    {
        stocks[i].volatility = calculateVolatility(stocks[i]);
    }

    // Print the stock market data
    for (int i = 0; i < 3; i++)
    {
        printf("%s: %.2f, %.2f, %.2f, %.2f\n", stocks[i].name, stocks[i].currentPrice, stocks[i].previousPrice, stocks[i].change, stocks[i].volatility);
    }

    return 0;
}