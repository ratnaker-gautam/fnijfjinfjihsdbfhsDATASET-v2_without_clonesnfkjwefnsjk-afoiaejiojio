//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STOCKS 50
#define MAX_NAME_LEN 20
#define MAX_SYMBOL_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    double price;
    int quantity;
} Stock;

void addStock(Stock* stocks, int numStocks, char* name, char* symbol, double price, int quantity) {
    for (int i = 0; i < numStocks; i++) {
        if (stocks[i].name[0] == '\0') {
            strcpy(stocks[i].name, name);
            strcpy(stocks[i].symbol, symbol);
            stocks[i].price = price;
            stocks[i].quantity = quantity;
            return;
        }
    }
    printf("Error: Cannot add more than %d stocks\n", MAX_STOCKS);
}

void updateStockPrice(Stock* stocks, int numStocks, char* symbol, double price) {
    for (int i = 0; i < numStocks; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            stocks[i].price = price;
            return;
        }
    }
    printf("Error: Stock not found\n");
}

void updateStockQuantity(Stock* stocks, int numStocks, char* symbol, int quantity) {
    for (int i = 0; i < numStocks; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            stocks[i].quantity = quantity;
            return;
        }
    }
    printf("Error: Stock not found\n");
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
        if (stocks[i].name[0]!= '\0') {
            printStock(stocks[i]);
        }
    }
}

int main() {
    Stock stocks[MAX_STOCKS];
    int numStocks = 0;

    addStock(stocks, numStocks, "Apple", "AAPL", 150.00, 100);
    addStock(stocks, numStocks, "Microsoft", "MSFT", 200.00, 50);
    addStock(stocks, numStocks, "Google", "GOOG", 1000.00, 25);

    printStocks(stocks, numStocks);

    updateStockPrice(stocks, numStocks, "AAPL", 160.00);
    updateStockQuantity(stocks, numStocks, "MSFT", 75);

    printStocks(stocks, numStocks);

    return 0;
}