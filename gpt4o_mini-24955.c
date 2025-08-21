//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    float price;
    float change;
} Stock;

void displayStock(Stock stock) {
    printf("%-15s | Price: $%.2f | Change: %.2f%%\n", stock.name, stock.price, stock.change);
}

void updateStockPrices(Stock* stocks, int count) {
    srand(time(NULL));

    for (int i = 0; i < count; i++) {
        float change = ((rand() % 100) - 50) / 100.0; // Random change between -0.50 and 0.50
        stocks[i].price += change;
        stocks[i].change = change;
    }
}

void displayAllStocks(Stock* stocks, int count) {
    printf("\nStock Market Tracker\n");
    printf("-------------------------------\n");
    printf("%-15s | Price      | Change\n", "Stock Name");
    printf("-------------------------------\n");
    
    for (int i = 0; i < count; i++) {
        displayStock(stocks[i]);
    }
    printf("-------------------------------\n");
}

int main() {
    Stock stocks[MAX_STOCKS];
    int stockCount = 0;
    char choice;

    // Initial stock data
    strcpy(stocks[stockCount].name, "AAPL");
    stocks[stockCount].price = 150.00;
    stocks[stockCount].change = 0.0;
    stockCount++;

    strcpy(stocks[stockCount].name, "GOOGL");
    stocks[stockCount].price = 2800.00;
    stocks[stockCount].change = 0.0;
    stockCount++;

    strcpy(stocks[stockCount].name, "AMZN");
    stocks[stockCount].price = 3400.00;
    stocks[stockCount].change = 0.0;
    stockCount++;
    
    strcpy(stocks[stockCount].name, "MSFT");
    stocks[stockCount].price = 299.00;
    stocks[stockCount].change = 0.0;
    stockCount++;

    printf("\nWelcome to the Amazing Stock Market Tracker!\n");
    
    // Main loop
    do {
        printf("\nPress 'u' to update stock prices, 'd' to display all stocks, 'q' to quit: ");
        scanf(" %c", &choice);

        switch (choice) {
            case 'u':
                updateStockPrices(stocks, stockCount);
                printf("Stock prices updated! Get ready for the changes!\n");
                break;
            case 'd':
                displayAllStocks(stocks, stockCount);
                break;
            case 'q':
                printf("Thank you for using the Stock Market Tracker! Bye!\n");
                break;
            default:
                printf("Oops! That's not a valid option! Please try again!\n");
        }
    } while (choice != 'q');

    return 0;
}