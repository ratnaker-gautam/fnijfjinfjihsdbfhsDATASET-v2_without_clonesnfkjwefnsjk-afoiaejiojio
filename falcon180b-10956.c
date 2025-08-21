//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 50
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

    int idx = numStocks;
    numStocks++;

    strncpy(stocks[idx].name, name, MAX_NAME_LEN);
    strncpy(stocks[idx].symbol, symbol, MAX_SYMBOL_LEN);
    stocks[idx].price = price;
    stocks[idx].quantity = quantity;
}

void printStock(Stock stock) {
    printf("Name: %s\n", stock.name);
    printf("Symbol: %s\n", stock.symbol);
    printf("Price: $%.2f\n", stock.price);
    printf("Quantity: %d\n\n", stock.quantity);
}

void printStocks(Stock* stocks, int numStocks) {
    printf("Stocks:\n");
    for (int i = 0; i < numStocks; i++) {
        printStock(stocks[i]);
    }
}

int main() {
    Stock stocks[MAX_STOCKS];
    int numStocks = 0;

    addStock(stocks, numStocks, "Apple Inc.", "AAPL", 150.00, 100);
    addStock(stocks, numStocks, "Microsoft Corporation", "MSFT", 200.00, 50);
    addStock(stocks, numStocks, "Amazon.com Inc.", "AMZN", 3000.00, 10);

    printStocks(stocks, numStocks);

    return 0;
}