//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 100
#define SYMBOL_LENGTH 10
#define NAME_LENGTH 50

typedef struct {
    char symbol[SYMBOL_LENGTH];
    char name[NAME_LENGTH];
    float price;
    float change;
} Stock;

typedef struct {
    Stock stocks[MAX_STOCKS];
    int count;
} StockMarket;

void initializeMarket(StockMarket* market) {
    market->count = 0;
    strcpy(market->stocks[market->count].symbol, "AAPL");
    strcpy(market->stocks[market->count].name, "Apple Inc.");
    market->stocks[market->count].price = 145.30;
    market->stocks[market->count].change = 1.23;
    market->count++;

    strcpy(market->stocks[market->count].symbol, "GOOGL");
    strcpy(market->stocks[market->count].name, "Alphabet Inc.");
    market->stocks[market->count].price = 2729.89;
    market->stocks[market->count].change = 5.01;
    market->count++;

    strcpy(market->stocks[market->count].symbol, "AMZN");
    strcpy(market->stocks[market->count].name, "Amazon.com Inc.");
    market->stocks[market->count].price = 3344.94;
    market->stocks[market->count].change = -10.40;
    market->count++;
}

void printStockInfo(Stock stock) {
    printf("Symbol: %s\n", stock.symbol);
    printf("Company Name: %s\n", stock.name);
    printf("Current Price: $%.2f\n", stock.price);
    printf("Price Change: $%.2f\n", stock.change);
    printf("-------------------------\n");
}

void displayMarket(StockMarket* market) {
    printf("=== Stock Market Tracker ===\n");
    for (int i = 0; i < market->count; i++) {
        printStockInfo(market->stocks[i]);
    }
}

void updateStockPrice(StockMarket* market) {
    srand(time(NULL));
    for (int i = 0; i < market->count; i++) {
        float randomChange = ((rand() % 2001) - 1000) / 100.0; // Change between -10.00 and +10.00
        market->stocks[i].price += randomChange;
        market->stocks[i].change = randomChange;
    }
}

void inputNewStock(StockMarket* market) {
    if (market->count >= MAX_STOCKS) {
        printf("Stock market is full! Cannot add new stock.\n");
        return;
    }

    printf("Enter Stock Symbol: ");
    scanf("%s", market->stocks[market->count].symbol);
    printf("Enter Company Name: ");
    scanf(" %[^\n]", market->stocks[market->count].name);
    printf("Enter Current Price: ");
    scanf("%f", &market->stocks[market->count].price);
    market->stocks[market->count].change = 0; // Initial change is 0
    market->count++;
    printf("New stock added successfully!\n");
}

int main() {
    StockMarket market;
    initializeMarket(&market);
    int choice;

    while (1) {
        printf("\n1. Display Market\n");
        printf("2. Update Stock Prices\n");
        printf("3. Add New Stock\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayMarket(&market);
                break;
            case 2:
                updateStockPrice(&market);
                printf("Stock prices updated!\n");
                break;
            case 3:
                inputNewStock(&market);
                break;
            case 4:
                printf("Exiting the Stock Market Tracker...\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}