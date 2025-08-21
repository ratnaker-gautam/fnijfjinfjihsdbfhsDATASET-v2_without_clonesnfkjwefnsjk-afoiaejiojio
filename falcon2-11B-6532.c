//Falcon2-11B DATASET v1.0 Category: Stock market tracker ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Global Variables
int numOfTrades = 0;
int buyPrice = 0;
int sellPrice = 0;
int profit = 0;
int buyQuantity = 0;
int sellQuantity = 0;
int totalTradedQuantity = 0;
int totalProfit = 0;
int totalTradedValue = 0;
int totalBuyValue = 0;
int totalSellValue = 0;
int currentTrade = 0;
int currentBuyPrice = 0;
int currentSellPrice = 0;
int currentTradeProfit = 0;
int currentBuyQuantity = 0;
int currentSellQuantity = 0;
int currentTotalTradedQuantity = 0;
int currentTotalProfit = 0;
int currentTotalTradedValue = 0;
int currentTotalBuyValue = 0;
int currentTotalSellValue = 0;
int currentTradeTotalBuyValue = 0;
int currentTradeTotalSellValue = 0;
int currentTradeTotalBuyQuantity = 0;
int currentTradeTotalSellQuantity = 0;
int currentTradeTotalProfit = 0;
int currentTradeTotalTradedQuantity = 0;
int currentTradeTotalTradedValue = 0;

// Function Definitions
void PrintReport(void) {
    printf("\n\n-------- Stock Market Tracker Report --------\n");
    printf("Total Trades: %d\n", numOfTrades);
    printf("Total Buy Price: $%.2f\n", totalBuyValue);
    printf("Total Sell Price: $%.2f\n", totalSellValue);
    printf("Total Profit: $%.2f\n", totalProfit);
    printf("Total Traded Quantity: %d\n", totalTradedQuantity);
    printf("Total Traded Value: $%.2f\n", totalTradedValue);
    printf("Average Buy Price: $%.2f\n", totalBuyValue / totalTradedQuantity);
    printf("Average Sell Price: $%.2f\n", totalSellValue / totalTradedQuantity);
    printf("Average Profit: $%.2f\n", totalProfit / totalTradedQuantity);
    printf("-------- End of Report --------\n");
}

// Main Function
int main() {
    // Initialize Variables
    srand(time(NULL)); // Random Seed

    while(1) {
        int choice;
        printf("\n\n--- Stock Market Tracker ---\n");
        printf("1. Buy\n");
        printf("2. Sell\n");
        printf("3. View Report\n");
        printf("4. Exit\n");
        printf("Enter Choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                buy();
                break;
            case 2:
                sell();
                break;
            case 3:
                PrintReport();
                break;
            case 4:
                return 0;
            default:
                printf("Invalid Choice\n");
        }
    }
}

// Buy Function
void buy() {
    int buyQuantity;
    int buyPrice;

    printf("\n\n--- Buy ---\n");
    printf("Enter Buy Quantity: ");
    scanf("%d", &buyQuantity);
    printf("Enter Buy Price: ");
    scanf("%d", &buyPrice);

    totalTradedQuantity += buyQuantity;
    totalTradedValue += buyPrice * buyQuantity;
    totalBuyValue += buyPrice * buyQuantity;

    numOfTrades++;
    buyPrice = (buyPrice + rand() % 100) / 100.0;
    buyQuantity = (buyQuantity + rand() % 10) / 10.0;

    printf("Buy Quantity: %d\n", buyQuantity);
    printf("Buy Price: $%.2f\n", buyPrice);
}

// Sell Function
void sell() {
    int sellQuantity;
    int sellPrice;

    printf("\n\n--- Sell ---\n");
    printf("Enter Sell Quantity: ");
    scanf("%d", &sellQuantity);
    printf("Enter Sell Price: ");
    scanf("%d", &sellPrice);

    totalTradedQuantity += sellQuantity;
    totalTradedValue += sellPrice * sellQuantity;
    totalSellValue += sellPrice * sellQuantity;

    numOfTrades++;
    sellPrice = (sellPrice + rand() % 100) / 100.0;
    sellQuantity = (sellQuantity + rand() % 10) / 10.0;

    printf("Sell Quantity: %d\n", sellQuantity);
    printf("Sell Price: $%.2f\n", sellPrice);
}