//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_COMPANIES 10
#define MAX_LENGTH 50

typedef struct {
    char name[MAX_LENGTH];
    float price;
    float change;
} Stock;

void displayStock(Stock stock) {
    printf("Company: %s\n", stock.name);
    printf("Current Price: $%.2f\n", stock.price);
    printf("Price Change: %.2f%%\n", stock.change);
    printf("------------------------------------------------\n");
}

void updateStockPrices(Stock *stocks, int count) {
    for (int i = 0; i < count; i++) {
        float variation = ((rand() % 200) - 100) / 100.0; // Random change between -1.0 and 1.0
        stocks[i].price += variation;
        stocks[i].change = (variation / (stocks[i].price - variation)) * 100.0; // Calculate the percentage change
    }
}

void displayAllStocks(Stock *stocks, int count) {
    printf("=== Stock Market Tracker ===\n");
    for (int i = 0; i < count; i++) {
        displayStock(stocks[i]);
    }
}

void initializeStocks(Stock *stocks, int count) {
    const char *companyNames[] = {"Apple", "Google", "Amazon", "Microsoft", "Tesla", "Facebook", "Netflix", "Nvidia", "Zoom", "Adobe"};
    
    for (int i = 0; i < count; i++) {
        strncpy(stocks[i].name, companyNames[i], MAX_LENGTH);
        stocks[i].price = (rand() % 1000) + 1; // Initial price between 1 and 1000
        stocks[i].change = 0.0;
    }
}

void sortStocks(Stock *stocks, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (stocks[j].change < stocks[j + 1].change) {
                Stock temp = stocks[j];
                stocks[j] = stocks[j + 1];
                stocks[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));

    Stock stocks[MAX_COMPANIES];
    initializeStocks(stocks, MAX_COMPANIES);

    char choice;
    do {
        printf("Choose an option:\n");
        printf("1. Display all stocks\n");
        printf("2. Update stock prices\n");
        printf("3. Sort stocks by change\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        choice = getchar();
        getchar();  // To consume the newline character after the choice

        switch(choice) {
            case '1':
                displayAllStocks(stocks, MAX_COMPANIES);
                break;

            case '2':
                updateStockPrices(stocks, MAX_COMPANIES);
                printf("Stock prices updated!\n");
                break;

            case '3':
                sortStocks(stocks, MAX_COMPANIES);
                printf("Stocks sorted by price change!\n");
                break;

            case '4':
                printf("Exiting the stock market tracker. Stay shocked!\n");
                break;

            default:
                printf("Invalid choice! Please try again.\n");
                break;
        }
    } while(choice != '4');

    return 0;
}