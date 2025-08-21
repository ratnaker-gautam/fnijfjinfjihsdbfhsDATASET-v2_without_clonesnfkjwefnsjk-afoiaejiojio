//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the Stock Market Tracker structure
typedef struct StockMarketTracker {
    char name[20];
    int currentPrice;
    int previousPrice;
    double changePercent;
} StockMarketTracker;

// Function to calculate the change percent
double calculateChangePercent(int currentPrice, int previousPrice) {
    double changePercent = (double) (currentPrice - previousPrice) / previousPrice * 100.0;
    return changePercent;
}

int main() {
    // Create a list of Stock Market Tracker objects
    StockMarketTracker trackerList[] = {
        {"Apple", 150, 140, 0.0},
        {"Microsoft", 200, 190, 0.0},
        {"Amazon", 120, 110, 0.0},
        {"Tesla", 250, 240, 0.0}
    };

    // Print the stock market tracker information
    for (int i = 0; i < 4; i++) {
        printf("Name: %s\n", trackerList[i].name);
        printf("Current Price: %d\n", trackerList[i].currentPrice);
        printf("Previous Price: %d\n", trackerList[i].previousPrice);
        printf("Change Percent: %.2f%%\n", trackerList[i].changePercent);
        printf("\n");
    }

    // Calculate the change percent for each stock market tracker object
    for (int i = 0; i < 4; i++) {
        trackerList[i].changePercent = calculateChangePercent(trackerList[i].currentPrice, trackerList[i].previousPrice);
    }

    // Print the updated stock market tracker information
    for (int i = 0; i < 4; i++) {
        printf("Name: %s\n", trackerList[i].name);
        printf("Current Price: %d\n", trackerList[i].currentPrice);
        printf("Previous Price: %d\n", trackerList[i].previousPrice);
        printf("Change Percent: %.2f%%\n", trackerList[i].changePercent);
        printf("\n");
    }

    return 0;
}