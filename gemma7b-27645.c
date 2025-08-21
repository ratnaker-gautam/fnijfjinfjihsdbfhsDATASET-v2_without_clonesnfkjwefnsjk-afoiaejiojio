//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the stock market tracker structure
typedef struct StockMarketTracker
{
    char name[20];
    double currentPrice;
    double previousPrice;
    double change;
    double volatility;
} StockMarketTracker;

// Create a function to calculate the volatility of a stock
double calculateVolatility(double previousPrice, double currentPrice)
{
    double change = currentPrice - previousPrice;
    double volatility = (change / previousPrice) * 100;
    return volatility;
}

// Create a function to display the stock market tracker information
void displayStockMarketTracker(StockMarketTracker *tracker)
{
    printf("%s: ", tracker->name);
    printf("Current Price: %.2lf\n", tracker->currentPrice);
    printf("Previous Price: %.2lf\n", tracker->previousPrice);
    printf("Change: %.2lf%\n", tracker->change);
    printf("Volatility: %.2lf%\n", tracker->volatility);
    printf("\n");
}

int main()
{
    // Create an array of stock market trackers
    StockMarketTracker trackers[] =
    {
        {"Apple", 150.0, 140.0, 10.0, calculateVolatility(140.0, 150.0)},
        {"Microsoft", 200.0, 190.0, 10.0, calculateVolatility(190.0, 200.0)},
        {"Google", 120.0, 110.0, 10.0, calculateVolatility(110.0, 120.0)}
    };

    // Display the stock market tracker information
    for (int i = 0; i < 3; i++)
    {
        displayStockMarketTracker(&trackers[i]);
    }

    return 0;
}