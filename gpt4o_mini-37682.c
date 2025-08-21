//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 100
#define NAME_LENGTH 30

typedef struct {
    char name[NAME_LENGTH];
    float price;
    float change;
} Stock;

void displayStocks(Stock stocks[], int count) {
    printf("\nStock Market Tracker:\n");
    printf("---------------------------------------------------------\n");
    printf("| %-25s | %8s | %8s |\n", "Stock Name", "Price", "Change");
    printf("---------------------------------------------------------\n");
    
    for (int i = 0; i < count; i++) {
        printf("| %-25s | $%7.2f | %+7.2f |\n", stocks[i].name, stocks[i].price, stocks[i].change);
    }
    printf("---------------------------------------------------------\n");
}

void generateRandomStockData(Stock* stock) {
    snprintf(stock->name, NAME_LENGTH, "Stock-%d", rand() % 1000);
    stock->price = ((float)(rand() % 10000) / 100); // Random price between $0.00 to $100.00
    stock->change = ((float)(rand() % 2000 - 1000) / 100); // Random change from -$10.00 to +$10.00
}

void updateStockPrices(Stock stocks[], int count) {
    for (int i = 0; i < count; i++) {
        float randomFactor = ((float)(rand() % 1000) / 10000) - 0.05; // Change price by up to +/- 5%
        stocks[i].price += stocks[i].price * randomFactor;
        stocks[i].change = stocks[i].price - (stocks[i].price - randomFactor * stocks[i].price);
    }
}

void startTracking(Stock stocks[], int count) {
    char command[10];
    while (1) {
        printf("\nEnter 'refresh' to update stock prices or 'exit' to quit: ");
        scanf("%s", command);

        if (strcmp(command, "refresh") == 0) {
            updateStockPrices(stocks, count);
            displayStocks(stocks, count);
        }
        else if (strcmp(command, "exit") == 0) {
            printf("Exiting Stock Market Tracker. Goodbye!\n");
            break;
        }
        else {
            printf("Invalid command. Please try again.\n");
        }
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    Stock stocks[MAX_STOCKS];
    int stockCount = 10; // Number of stocks to track

    // Generate random stock data
    for (int i = 0; i < stockCount; i++) {
        generateRandomStockData(&stocks[i]);
    }

    // Initial display of stocks
    displayStocks(stocks, stockCount);

    // Start tracking stock prices
    startTracking(stocks, stockCount);
    
    return 0;
}