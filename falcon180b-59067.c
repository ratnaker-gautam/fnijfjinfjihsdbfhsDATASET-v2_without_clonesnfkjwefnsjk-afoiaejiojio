//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 20
#define MAX_SYMBOL_LEN 10
#define MAX_PRICE_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    double price;
    int quantity;
} Stock;

void initStock(Stock* stock) {
    strcpy(stock->name, "");
    strcpy(stock->symbol, "");
    stock->price = 0;
    stock->quantity = 0;
}

void printStock(Stock stock) {
    printf("Name: %s\n", stock.name);
    printf("Symbol: %s\n", stock.symbol);
    printf("Price: $%.2f\n", stock.price);
    printf("Quantity: %d\n", stock.quantity);
}

int compareStocks(const void* a, const void* b) {
    const Stock* stockA = (const Stock*)a;
    const Stock* stockB = (const Stock*)b;

    int result = strcmp(stockA->symbol, stockB->symbol);

    if (result == 0) {
        result = strcmp(stockA->name, stockB->name);
    }

    return result;
}

int main() {
    Stock stocks[MAX_STOCKS];
    int numStocks = 0;

    initStock(&stocks[numStocks]);
    strcpy(stocks[numStocks].name, "Apple");
    strcpy(stocks[numStocks].symbol, "AAPL");
    stocks[numStocks].price = 123.45;
    stocks[numStocks].quantity = 100;
    numStocks++;

    initStock(&stocks[numStocks]);
    strcpy(stocks[numStocks].name, "Google");
    strcpy(stocks[numStocks].symbol, "GOOG");
    stocks[numStocks].price = 345.67;
    stocks[numStocks].quantity = 200;
    numStocks++;

    qsort(stocks, numStocks, sizeof(Stock), compareStocks);

    for (int i = 0; i < numStocks; i++) {
        printStock(stocks[i]);
    }

    return 0;
}