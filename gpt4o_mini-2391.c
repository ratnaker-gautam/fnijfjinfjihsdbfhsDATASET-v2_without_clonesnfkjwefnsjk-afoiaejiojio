//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SYMBOL_LENGTH 10
#define MAX_COMPANIES 50
#define MAX_NAME_LENGTH 50

typedef struct {
    char symbol[MAX_SYMBOL_LENGTH];
    char name[MAX_NAME_LENGTH];
    float price;
} Stock;

Stock stocks[MAX_COMPANIES];
int stockCount = 0;

void initializeStocks() {
    strcpy(stocks[stockCount].symbol, "AAPL");
    strcpy(stocks[stockCount].name, "Apple Inc.");
    stocks[stockCount++].price = (rand() % 300) + 100; // Random price between 100 and 300

    strcpy(stocks[stockCount].symbol, "GOOGL");
    strcpy(stocks[stockCount].name, "Alphabet Inc.");
    stocks[stockCount++].price = (rand() % 2500) + 1500; // Random price between 1500 and 4000

    strcpy(stocks[stockCount].symbol, "AMZN");
    strcpy(stocks[stockCount].name, "Amazon.com Inc.");
    stocks[stockCount++].price = (rand() % 3500) + 1000; // Random price between 1000 and 4500

    strcpy(stocks[stockCount].symbol, "MSFT");
    strcpy(stocks[stockCount].name, "Microsoft Corp.");
    stocks[stockCount++].price = (rand() % 300) + 200; // Random price between 200 and 500

    strcpy(stocks[stockCount].symbol, "TSLA");
    strcpy(stocks[stockCount].name, "Tesla Inc.");
    stocks[stockCount++].price = (rand() % 800) + 300; // Random price between 300 and 1100

    // Add more stocks as required
}

float fetchStockPrice(const char* symbol) {
    for (int i = 0; i < stockCount; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            // Simulating price change
            stocks[i].price += (rand() % 10) - 5; // Random change between -5 and +5
            return stocks[i].price;
        }
    }
    return -1.0; // Stock not found
}

void displayStockMenu() {
    printf("\nStock Market Tracker Menu:\n");
    printf("1. Fetch Stock Price\n");
    printf("2. Display All Stocks\n");
    printf("3. Exit\n");
    printf("Choose an option: ");
}

void displayAllStocks() {
    printf("\nAvailable Stocks:\n");
    for (int i = 0; i < stockCount; i++) {
        printf("%s: %s - $%.2f\n", stocks[i].symbol, stocks[i].name, stocks[i].price);
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    initializeStocks();

    int choice;
    char symbol[MAX_SYMBOL_LENGTH];
    while (1) {
        displayStockMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter stock symbol: ");
                scanf("%s", symbol);
                float price = fetchStockPrice(symbol);
                if (price != -1.0) {
                    printf("Current price of %s: $%.2f\n", symbol, price);
                } else {
                    printf("Stock symbol '%s' not found.\n", symbol);
                }
                break;
            case 2:
                displayAllStocks();
                break;
            case 3:
                printf("Exiting the Stock Market Tracker. Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}