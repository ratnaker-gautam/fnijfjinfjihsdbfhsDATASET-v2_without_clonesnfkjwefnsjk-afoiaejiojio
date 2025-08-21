//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 10
#define TICKER_LENGTH 5
#define MAX_NAME_LENGTH 30

typedef struct {
    char ticker[TICKER_LENGTH];
    char companyName[MAX_NAME_LENGTH];
    float stockPrice;
    float changePercentage;
} Stock;

void generateRandomData(Stock* stock) {
    snprintf(stock->ticker, TICKER_LENGTH, "STK%d", rand() % 100);
    snprintf(stock->companyName, MAX_NAME_LENGTH, "Company%d", rand() % 1000);
    stock->stockPrice = (float)(rand() % 5000) / 100; // Price between 0.00 - 50.00
    stock->changePercentage = ((float)(rand() % 200 - 100)) / 100; // Change between -1.00 - 1.00
}

void printHeader() {
    printf("~~~~~~~~~~~~~~~~~~~~~~~\n");
    printf("~~~        📈  Stock Market Tracker  📉     ~~~\n");
    printf("~~~~~~~~~~~~~~~~~~~~~~~\n");
    printf("| Ticker | Company        | Price   | Change |\n");
    printf("|--------|----------------|---------|--------|\n");
}

void printStocks(Stock stocks[], int count) {
    for (int i = 0; i < count; i++) {
        printf("| %-6s | %-14s | $%-6.2f | %-6.2f%% |\n",
               stocks[i].ticker,
               stocks[i].companyName,
               stocks[i].stockPrice,
               stocks[i].changePercentage);
    }
    printf("~~~~~~~~~~~~~~~~~~~~~~~\n");
}

void updateStock(Stock* stock) {
    float randomChange = ((float)(rand() % 201 - 100)) / 100; // Random change -1.00 to +1.00
    stock->stockPrice += randomChange; // Update the stock price
    if (stock->stockPrice < 0) stock->stockPrice = 0; // Prevent negative price
    stock->changePercentage = (randomChange / stock->stockPrice) * 100; // Update change percentage
}

void sleepForSomeTime(int seconds) {
    printf("Taking a deep breath...\n");
    sleep(seconds);
}

// Main program
int main() {
    srand(time(NULL)); // Seed for random number generation

    Stock stocks[MAX_STOCKS];
    for (int i = 0; i < MAX_STOCKS; i++) {
        generateRandomData(&stocks[i]);
    }

    int choice;

    do {
        printHeader();
        printStocks(stocks, MAX_STOCKS);

        printf("Choose an action:\n");
        printf("1. Update stock prices\n");
        printf("2. Refresh stocks data\n");
        printf("3. Exit\n");
        printf("Enter your choice (1-3): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Updating stock prices...\n");
                sleepForSomeTime(2);
                for (int i = 0; i < MAX_STOCKS; i++) {
                    updateStock(&stocks[i]);
                }
                break;
            case 2:
                printf("Refreshing stocks data...\n");
                sleepForSomeTime(2);
                for (int i = 0; i < MAX_STOCKS; i++) {
                    generateRandomData(&stocks[i]);
                }
                break;
            case 3:
                printf("Exiting the stock market tracker... Good luck!\n");
                break;
            default:
                printf("Invalid selection! Please choose wisely.\n");
                break;
        }
    } while (choice != 3);

    return 0;
}