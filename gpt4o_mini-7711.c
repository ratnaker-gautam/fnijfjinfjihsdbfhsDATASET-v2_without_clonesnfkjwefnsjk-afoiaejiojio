//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 10
#define NAME_LEN 30

typedef struct {
    char name[NAME_LEN];
    float price;
    int shares;
} Stock;

void initializeStocks(Stock stocks[], int *count) {
    *count = 0;
    strcpy(stocks[(*count)++].name, "Apple Inc.");
    strcpy(stocks[(*count)++].name, "Microsoft Corp.");
    strcpy(stocks[(*count)++].name, "Google LLC");
    strcpy(stocks[(*count)++].name, "Amazon.com Inc.");
    strcpy(stocks[(*count)++].name, "Tesla Inc.");
}

void updateStockPrice(Stock *stock) {
    stock->price += ((float)(rand() % 401) - 200) / 100;  // Change price by +/- 2.00
}

void displayStocks(const Stock stocks[], int count) {
    printf("\nStock Market Tracker\n");
    printf("---------------------\n");
    for (int i = 0; i < count; i++) {
        printf("Stock: %s | Price: $%.2f | Shares: %d\n", stocks[i].name, stocks[i].price, stocks[i].shares);
    }
    printf("---------------------\n");
}

void buyShares(Stock stocks[], int count) {
    char stockName[NAME_LEN];
    int sharesToBuy;
    
    printf("Enter the stock name to buy shares: ");
    scanf("%s", stockName);
    printf("Enter number of shares to buy: ");
    scanf("%d", &sharesToBuy);
    
    for (int i = 0; i < count; i++) {
        if (strcmp(stocks[i].name, stockName) == 0) {
            stocks[i].shares += sharesToBuy;
            printf("Purchased %d shares of %s.\n", sharesToBuy, stocks[i].name);
            return;
        }
    }
    printf("Stock not found!\n");
}

void sellShares(Stock stocks[], int count) {
    char stockName[NAME_LEN];
    int sharesToSell;

    printf("Enter the stock name to sell shares: ");
    scanf("%s", stockName);
    printf("Enter number of shares to sell: ");
    scanf("%d", &sharesToSell);

    for (int i = 0; i < count; i++) {
        if (strcmp(stocks[i].name, stockName) == 0) {
            if (stocks[i].shares >= sharesToSell) {
                stocks[i].shares -= sharesToSell;
                printf("Sold %d shares of %s.\n", sharesToSell, stocks[i].name);
                return;
            }
            printf("Not enough shares to sell!\n");
            return;
        }
    }
    printf("Stock not found!\n");
}

int main() {
    Stock stocks[MAX_STOCKS];
    int stockCount;
    srand(time(NULL));  // Seed for random price updates

    initializeStocks(stocks, &stockCount);

    while (1) {
        int choice;
        printf("\n1. Display Stocks\n");
        printf("2. Buy Shares\n");
        printf("3. Sell Shares\n");
        printf("4. Update Stock Prices\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayStocks(stocks, stockCount);
                break;
            case 2:
                buyShares(stocks, stockCount);
                break;
            case 3:
                sellShares(stocks, stockCount);
                break;
            case 4:
                for (int i = 0; i < stockCount; i++) {
                    updateStockPrice(&stocks[i]);
                }
                printf("Stock prices updated.\n");
                break;
            case 5:
                printf("Exiting program.\n");
                exit(0);
            default:
                printf("Invalid option! Try again.\n");
        }
    }

    return 0;
}