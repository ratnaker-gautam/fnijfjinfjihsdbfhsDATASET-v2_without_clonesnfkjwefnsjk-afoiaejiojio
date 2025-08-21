//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the Stock Market Tracker structure
typedef struct StockMarketTracker {
    char companyName[20];
    double currentPrice;
    double previousPrice;
    double change;
    double percentageChange;
} StockMarketTracker;

// Create a function to update the stock market tracker
void updateStockMarketTracker(StockMarketTracker *tracker, double newPrice) {
    tracker->previousPrice = tracker->currentPrice;
    tracker->currentPrice = newPrice;
    tracker->change = newPrice - tracker->previousPrice;
    tracker->percentageChange = (newPrice - tracker->previousPrice) / tracker->previousPrice * 100;
}

// Create a function to print the stock market tracker
void printStockMarketTracker(StockMarketTracker *tracker) {
    printf("Company Name: %s\n", tracker->companyName);
    printf("Current Price: %.2lf\n", tracker->currentPrice);
    printf("Previous Price: %.2lf\n", tracker->previousPrice);
    printf("Change: %.2lf\n", tracker->change);
    printf("Percentage Change: %.2lf%%\n", tracker->percentageChange);
}

int main() {
    // Create a stock market tracker
    StockMarketTracker tracker;

    // Initialize the stock market tracker
    strcpy(tracker.companyName, "Apple Inc.");
    tracker.currentPrice = 150.00;
    tracker.previousPrice = 145.00;
    tracker.change = 5.00;
    tracker.percentageChange = 3.41;

    // Update the stock market tracker
    updateStockMarketTracker(&tracker, 155.00);

    // Print the stock market tracker
    printStockMarketTracker(&tracker);

    return 0;
}