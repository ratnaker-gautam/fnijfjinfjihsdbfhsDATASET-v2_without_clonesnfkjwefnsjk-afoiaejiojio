//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 100
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
    float change;
} Stock;

void displayStock(Stock stock) {
    printf("%-15s | $%.2f | %+5.2f%%\n", stock.name, stock.price, stock.change);
}

float randomChange() {
    return ((rand() % 2000) - 1000) / 100.0; // Random change between -10.00% to +10.00%
}

void updateStockPrices(Stock stocks[], int numStocks) {
    for (int i = 0; i < numStocks; i++) {
        stocks[i].change = randomChange();
        stocks[i].price += stocks[i].price * (stocks[i].change / 100.0);
        if (stocks[i].price < 0) stocks[i].price = 0; // Prevent negative stock prices
    }
}

void displayStocks(Stock stocks[], int numStocks) {
    printf("\nStock Tracker\n");
    printf("=========================\n");
    printf("%-15s | Price     | Change\n", "Stock Name");
    printf("=========================\n");
    for (int i = 0; i < numStocks; i++) {
        displayStock(stocks[i]);
    }
    printf("=========================\n");
}

void initializeStocks(Stock stocks[], int numStocks) {
    const char *stockNames[] = {
        "Apple", "Google", "Microsoft", "Amazon", "Tesla",
        "Meta", "Netflix", "Nvidia", "Adobe", "Salesforce"
    };

    for (int i = 0; i < numStocks; i++) {
        strncpy(stocks[i].name, stockNames[i], MAX_NAME_LENGTH);
        stocks[i].price = (rand() % 10000) / 100.0; // Random price between $0 to $100.00
        stocks[i].change = 0; // Initial change
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    Stock stocks[MAX_STOCKS];
    int numStocks = 10; // Number of stocks to track

    initializeStocks(stocks, numStocks);
    displayStocks(stocks, numStocks);

    char userCommand;
    do {
        printf("Press 'u' to update stock prices, 'q' to quit: ");
        scanf(" %c", &userCommand);

        if (userCommand == 'u') {
            updateStockPrices(stocks, numStocks);
            displayStocks(stocks, numStocks);
        }

    } while (userCommand != 'q');

    printf("Thank you for using the Stock Market Tracker!\n");
    return 0;
}