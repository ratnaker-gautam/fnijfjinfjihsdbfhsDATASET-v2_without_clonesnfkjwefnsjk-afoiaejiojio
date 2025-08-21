//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 10
#define MAX_NAME_LEN 20
#define MAX_SYMBOL_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    double price;
    int quantity;
} Stock;

void addStock(Stock* stocks, int numStocks, char* name, char* symbol, double price, int quantity) {
    if (numStocks >= MAX_STOCKS) {
        printf("Error: Maximum number of stocks reached.\n");
        return;
    }

    strncpy(stocks[numStocks].name, name, MAX_NAME_LEN);
    strncpy(stocks[numStocks].symbol, symbol, MAX_SYMBOL_LEN);
    stocks[numStocks].price = price;
    stocks[numStocks].quantity = quantity;

    printf("Stock added: %s (%s) at $%.2f with %d shares\n", name, symbol, price, quantity);

    numStocks++;
}

void updateStockPrice(Stock* stocks, int numStocks, char* symbol, double price) {
    for (int i = 0; i < numStocks; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            stocks[i].price = price;
            printf("Stock price updated: %s at $%.2f\n", stocks[i].name, price);
            break;
        }
    }
}

void sellStock(Stock* stocks, int numStocks, char* symbol, int quantity) {
    for (int i = 0; i < numStocks; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            if (stocks[i].quantity >= quantity) {
                stocks[i].quantity -= quantity;
                printf("Stock sold: %s (%s) - %d shares at $%.2f\n", stocks[i].name, stocks[i].symbol, quantity, stocks[i].price);
            } else {
                printf("Error: Not enough shares of %s (%s) to sell %d.\n", stocks[i].name, stocks[i].symbol, quantity);
            }
            break;
        }
    }
}

void printStockPortfolio(Stock* stocks, int numStocks) {
    printf("\nStock Portfolio:\n");
    printf("--------------------\n");

    for (int i = 0; i < numStocks; i++) {
        printf("%s (%s) - %d shares at $%.2f\n", stocks[i].name, stocks[i].symbol, stocks[i].quantity, stocks[i].price);
    }
}

int main() {
    Stock stocks[MAX_STOCKS];
    int numStocks = 0;

    addStock(stocks, numStocks, "Apple Inc.", "AAPL", 150.00, 100);
    addStock(stocks, numStocks, "Microsoft Corporation", "MSFT", 250.50, 50);
    addStock(stocks, numStocks, "Amazon.com Inc.", "AMZN", 3500.00, 10);

    printStockPortfolio(stocks, numStocks);

    updateStockPrice(stocks, numStocks, "AAPL", 160.00);
    sellStock(stocks, numStocks, "MSFT", 25);

    printStockPortfolio(stocks, numStocks);

    return 0;
}