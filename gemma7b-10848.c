//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the Stock Market Tracker structure
typedef struct StockMarketTracker {
    char name[20];
    double currentPrice;
    double previousPrice;
    int change;
    time_t timestamp;
} StockMarketTracker;

// Function to print the stock market tracker information
void printStockMarketTracker(StockMarketTracker *tracker) {
    printf("Name: %s\n", tracker->name);
    printf("Current Price: %.2lf\n", tracker->currentPrice);
    printf("Previous Price: %.2lf\n", tracker->previousPrice);
    printf("Change: %d%\n", tracker->change);
    printf("Timestamp: %s\n", ctime(tracker->timestamp));
    printf("\n");
}

// Function to update the stock market tracker information
void updateStockMarketTracker(StockMarketTracker *tracker, double newPrice) {
    tracker->previousPrice = tracker->currentPrice;
    tracker->currentPrice = newPrice;

    if (newPrice > tracker->previousPrice) {
        tracker->change = (int)((newPrice - tracker->previousPrice) / tracker->previousPrice * 100);
    } else {
        tracker->change = (int)((tracker->previousPrice - newPrice) / tracker->previousPrice * 100);
    }

    tracker->timestamp = time(NULL);
}

int main() {
    // Create a stock market tracker
    StockMarketTracker tracker;

    // Initialize the stock market tracker
    strcpy(tracker.name, "Apple");
    tracker.currentPrice = 100.0;
    tracker.previousPrice = 100.0;
    tracker.change = 0;
    tracker.timestamp = time(NULL);

    // Update the stock market tracker information
    updateStockMarketTracker(&tracker, 102.0);

    // Print the stock market tracker information
    printStockMarketTracker(&tracker);

    return 0;
}